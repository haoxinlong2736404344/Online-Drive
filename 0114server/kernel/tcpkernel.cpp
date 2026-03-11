#include "tcpkernel.h"
IKernel*TCPKernel::m_pkernel=new TCPKernel;
TCPKernel::TCPKernel()
{
    m_pserver=new TCPServer;
    m_psql=new CMySql;
    strcpy(m_szSystemPath,"‪D:\\Online-Drive\\disk\\");
}

TCPKernel::~TCPKernel()
{
    delete m_pserver;
    m_pserver=NULL;

    delete m_psql;
    m_psql=NULL;
}

bool TCPKernel::open()
{
    if(!m_pserver->initNetWork())
        return false;
    if(!m_psql->ConnectMySql("localhost","root","hxl123..","0114disk"))
        return false;
    return true;
}

void TCPKernel::close()
{
    m_pserver->uninitNetWork();
    m_psql->DisConnect();
}

//处理数据客户端发来的数据
bool TCPKernel::dealData(SOCKET sock, const char *szbuf, int nlen)
{
    switch (*szbuf) {
    case _default_protocol_register_rq:
        registerrq(sock,szbuf);
        break;
    case _default_protocol_login_rq:
        loginrq(sock,szbuf);
        break;
    case _default_protocol_getfilelist_rq:
        getfilelistrq(sock,szbuf);
    case _default_protocol_uploadfileinfo_rq:
        uploadfilelistrq(sock,szbuf);
        break;
    case _default_protocol_uploadfileblock_rq:
        uploadfileblockrq(sock,szbuf);
    default:
        break;
    }
    return true;
}
// 获取文件列表
void TCPKernel::getfilelistrq(SOCKET sock, const char *szbuf)
{
    STRU_GETFILELISTRQ* lstrq=(STRU_GETFILELISTRQ*)szbuf;
    STRU_GETFILELISTRS lstrs;
    char szsql[SQLLINE]={0};
    //获取列表
    sprintf(szsql,"select f_name,f_size,f_uploadtime from myview where u_id=%ld",lstrq->m_userId);
    list<string> filelist;
    m_psql->SelectMySql(szsql,3,filelist);
    int i=0;
    while(filelist.size()>0)
    {
        string fileName=filelist.front();
        filelist.pop_front();
        string fileSize=filelist.front();
        filelist.pop_front();
        string fileUploadtime=filelist.front();
        filelist.pop_front();

        std::strcpy(lstrs.m_aryFileInfo[i].m_szFileName,fileName.c_str());
        std::strcpy(lstrs.m_aryFileInfo[i].m_szFileUploadTime,fileUploadtime.c_str());
        lstrs.m_aryFileInfo[i].m_filesize=atoll(fileSize.c_str());

        ++i;
        if(i==MAXSIZE||filelist.size()==0)
        {
            //发送回复
            lstrs.m_nFileNum=i;
            m_pserver->sendData(sock,(const char*)&lstrs,sizeof(lstrs));
            ZeroMemory(lstrs.m_aryFileInfo,sizeof(lstrs.m_aryFileInfo));
            i=0;
        }

    }
    //发送回复
}

void TCPKernel::uploadfilelistrq(SOCKET sock, const char *szbuf)
{
    STRU_UPLOADFILEINFORQ* psu=(STRU_UPLOADFILEINFORQ*)szbuf;
    STRU_UPLOADFILEINFORS su;

    std::strcpy(su.m_szFileName,psu->m_fileInfo.m_szFileName);
    strcpy(su.m_szFileMD5,psu->m_szFileMD5);
    su.m_pos=0; //上传断点
    char szsql[SQLLINE]={0};
    list<string>lststr;
    sprintf(szsql,"select u_id,f_id from myview where f_MDS ='%s' and f_name='%s'",psu->m_szFileMD5,psu->m_fileInfo.m_szFileName);
    m_psql->SelectMySql(szsql,2,lststr);

    //判断服务器是否存在该文件
    //1.1如果存在
    if(lststr.size()>0)
    {
        string strUserId=lststr.front();
        lststr.pop_front();
        string strFileId=lststr.front();
        lststr.pop_front();
        long long UserId=atoll(strUserId.c_str());
        long long FileId=atoll(strFileId.c_str());
        su.m_fileID=FileId;
        if(UserId==psu->UserId){

            //1.1.1自己传  重复上传
            su.m_szResult=_uploadfile_flash;
            //1.1.2断点续传 自己传过，但没有传完
            auto ite=m_lstFileInfo.begin();
            while(ite!=m_lstFileInfo.end())
            {
                if((*ite)->m_fileid==FileId)
                {
                    su.m_pos=(*ite)->m_filepos;
                    su.m_szResult=_uploadfile_continue;
                    break;

                }
                ite++;
            }



        }
        else
        {
            //1.1.3别人传过，服务器本身就有--秒传，记录信息，做文件映射，文件引用数+1
            su.m_szResult=_uploadfile_flash;
            sprintf(szsql,"update file set fcount =fcount+1 where f_MDS='%s' and f_name='%s'",psu->m_szFileMD5,psu->m_fileInfo.m_szFileName);
            m_psql->UpdateMySql(szsql);

            //文件映射
            sprintf(szsql,"insert into user_file(u_id,f_id) values(%lld,%lld)",psu->UserId,FileId);
            m_psql->UpdateMySql(szsql);
        }


    }
    //1.2如果不存在，则正常传输，记录文件信息，做文件映射，创建文件
    else{
        su.m_szResult=_uploadfile_normal;
        char szfilePath[260]={0};

        sprintf(szfilePath,"%s%lld\%s",m_szSystemPath,psu->UserId,psu->m_fileInfo.m_szFileName);

        FILE* pfile=fopen(szfilePath,"wb");

        sprintf(szsql,"insert into file(f_name,f_size,f_uploadtime,f_MDS,f_path) values('%s',%lld,'%s','%s','%s';",
                psu->m_fileInfo.m_szFileName,psu->m_fileInfo.m_filesize,psu->m_fileInfo.m_szFileUploadTime,psu->m_szFileMD5,szfilePath);

        if(m_psql->UpdateMySql(szsql))
        {
            //找到文件id
            sprintf(szsql,"select f_id from file where f_MDS='%s' and f_name='%s';",psu->m_szFileMD5,psu->m_fileInfo.m_szFileName);
            m_psql->SelectMySql(szsql,1,lststr);
            if(lststr.size()>0)
            {
                string strFileId=lststr.front();
                lststr.pop_front();
                long long fileId=atoll(strFileId.c_str());

                su.m_fileID=fileId;

                //文件映射  与用户绑定
                sprintf(szsql,"insert into user_file(u_id,f_id) values(%lld,%lld);",psu->UserId,fileId);
                m_psql->UpdateMySql(szsql);
            }
        }
        STRU_FILEINFO* p=new STRU_FILEINFO;
        p->m_fileid=su.m_fileID;
        p->m_filepos=0;
        p->m_filesize=psu->m_fileInfo.m_filesize;
        p->m_pfile=pfile;
        p->m_userid=psu->UserId;
        m_lstFileInfo.push_back(p);
    }

    //发送回复
    m_pserver->sendData(sock,(const char *)&su,sizeof(su));
}

void TCPKernel::uploadfileblockrq(SOCKET sock, const char *szbuf)
{
    //将传过来的文件信息写入文件中
    STRU_UPLOADFILEBLOCKRQ* psu=(STRU_UPLOADFILEBLOCKRQ*)szbuf;
    STRU_FILEINFO* p=NULL;
    auto ite=m_lstFileInfo.begin();
    while(ite!=m_lstFileInfo.end())
    {
        if((*ite)->m_fileid==psu->m_fileID)
        {
            p=*ite;
            break;
        }
        ite++;
    }
    int nWriteNum=fwrite(psu->m_szFileContent,sizeof(char),psu->m_filebocksize,p->m_pfile);
    if(nWriteNum>0)
    {
        p->m_filepos+=nWriteNum;
        if(p->m_filepos==p->m_filesize)
        {
            fclose(p->m_pfile);
            delete p;
            m_lstFileInfo.erase(ite);
        }
    }
}

//登录
void TCPKernel::loginrq(SOCKET sock, const char *szbuf)
{
    STRU_LOGINRQ* psl=(STRU_LOGINRQ*)szbuf;
    STRU_LOGINRS sl;
    sl.m_szResult=_login_usernoexists;
    char szsql[SQLLINE]={0};
    sprintf(szsql,"select u_id,u_password from user where u_name='%s' and tel=%lld",psl->m_szName,psl->m_tel);
    list<string>lststr;
    m_psql->SelectMySql(szsql,2,lststr);
    if(lststr.size()>0)
    {
        sl.m_szResult=_login_user_password_err;
        string strUserId=lststr.front();
        lststr.pop_front();
        string strPassword=lststr.front();
        lststr.pop_front();
        if(0==strcmp(strPassword.c_str(),psl->m_szPassword))
        {
            sl.m_szResult=_login_user_success;
            sl.m_userId=atoll(strUserId.c_str());
        }
    }

    m_pserver->sendData(sock,(const char*)&sl,sizeof(sl));

}

//注册
void TCPKernel::registerrq(SOCKET sock, const char *szbuf)
{
    STRU_REGISTERRQ* psr=(STRU_REGISTERRQ*)szbuf;
    char szsql[SQLLINE]={0};
    char szPath[260]={0};
    list<string> lststr;
    STRU_REGISTERRS sr;
    sr.m_szResult=_register_err;
    sprintf(szsql,"insert into user(u_name,tel,u_password) values('%s',%lld,'%s')",
            psr->m_szName,psr->m_tel,psr->m_szPassword);
    if(m_psql->UpdateMySql(szsql)){
        //获取用户id
        sprintf(szsql,"select u_id from user where u_name='%s' and tel=%lld",psr->m_szName,psr->m_tel);
        m_psql->SelectMySql(szsql,1,lststr);
        if(lststr.size()>0)
        {
            string strUserId=lststr.front();
            lststr.pop_front();
            sr.m_szResult=_register_success;

            sprintf(szPath,"%s%s",m_szSystemPath,strUserId.c_str());
            CreateDirectoryA(szPath,0);
        }


    }
    //将用户信息写入数据库
    //发送信息
    m_pserver->sendData(sock,(const char*)&sr,sizeof(sr));
}


