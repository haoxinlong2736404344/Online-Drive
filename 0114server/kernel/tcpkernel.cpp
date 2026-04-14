// 必须在本 .cpp 最先包含：先于 tcpkernel.h 内的 WinSock/mysql，否则易出现 MAXSIZE / 协议宏 C2065
#include "Packef.h"
#include "tcpkernel.h"
#include <cstring>
#include <cstdio>
#include <string>
#include <ctime>
#include <random>

static std::string escapeSql(const char *src)
{
    std::string r;
    if(!src)
        return r;
    for(int i=0; src[i] && i<MAXSIZE; ++i){
        if(src[i]=='\'')
            r += "''";
        else
            r += src[i];
    }
    return r;
}

static std::string normalizeShareCode(const char *src)
{
    std::string out;
    if(!src)
        return out;
    for(int i=0; src[i] && i<MAXSIZE; ++i){
        char c = src[i];
        if(c>='a' && c<='z')
            c = char(c - 'a' + 'A');
        if((c>='A' && c<='Z') || (c>='0' && c<='9'))
            out.push_back(c);
    }
    return out;
}

IKernel*TCPKernel::m_pkernel=new TCPKernel;
TCPKernel::TCPKernel()
{
    m_pserver=new TCPServer;
    m_psql=new CMySql;
    strcpy(m_szSystemPath,"D:\\Online-Drive\\disk\\");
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
        break;
    case _default_protocol_uploadfileinfo_rq:
        uploadfilelistrq(sock,szbuf);
        break;
    case _default_protocol_uploadfileblock_rq:
        uploadfileblockrq(sock,szbuf);
        break;
    case _default_protocol_searchfile_rq:
        searchfilerq(sock,szbuf);
        break;
    case _default_protocol_deletefile_rq:
        deletefilerq(sock,szbuf);
        break;
    case _default_protocol_downloadfileinfo_rq:
        downloadfileinforq(sock,szbuf);
        break;
    case _default_protocol_downloadfileblock_rq:
        downloadfileblockrq(sock,szbuf);
        break;
    case _default_protocol_sharefile_rq:
        sharefilerq(sock,szbuf);
        break;
    case _default_protocol_getfile_rq:
        getfilerq(sock,szbuf);
        break;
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
    sprintf(szsql,"select f_name,f_size,f_uploadtime from myview where u_id=%lld",lstrq->m_userId);
    list<string> filelist;
    m_psql->SelectMySql(szsql,3,filelist);
    if(filelist.size()==0){
        lstrs.m_nFileNum=0;
        m_pserver->sendData(sock,(const char*)&lstrs,sizeof(lstrs));
        return;
    }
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
}

void TCPKernel::searchfilerq(SOCKET sock, const char *szbuf)
{
    STRU_SEARCHFILERQ *rq=(STRU_SEARCHFILERQ*)szbuf;
    STRU_GETFILELISTRS lstrs;
    memset(&lstrs,0,sizeof(lstrs));
    lstrs.m_ntype=_default_protocol_searchfile_rs;
    char szsql[SQLLINE]={0};
    list<string> filelist;
    std::string esc=escapeSql(rq->m_szKeyword);
    if(esc.empty())
        sprintf(szsql,"select f_name,f_size,f_uploadtime from myview where u_id=%lld",rq->m_userId);
    else
        sprintf(szsql,"select f_name,f_size,f_uploadtime from myview where u_id=%lld and f_name like '%%%s%%'",
                rq->m_userId,esc.c_str());
    m_psql->SelectMySql(szsql,3,filelist);
    if(filelist.size()==0){
        lstrs.m_nFileNum=0;
        m_pserver->sendData(sock,(const char*)&lstrs,sizeof(lstrs));
        return;
    }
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
            lstrs.m_nFileNum=i;
            m_pserver->sendData(sock,(const char*)&lstrs,sizeof(lstrs));
            ZeroMemory(lstrs.m_aryFileInfo,sizeof(lstrs.m_aryFileInfo));
            i=0;
        }
    }
}

void TCPKernel::deletefilerq(SOCKET sock, const char *szbuf)
{
    STRU_DELETEFILERQ *rq=(STRU_DELETEFILERQ*)szbuf;
    STRU_DELETEFILERS rs;
    rs.m_szResult=_deletefile_fail;
    std::string esc=escapeSql(rq->m_szFileName);
    if(esc.empty()){
        m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
        return;
    }
    char szsql[SQLLINE]={0};
    list<string> lst;
    sprintf(szsql,"select f.f_id, f.f_name, f.f_count from file f inner join user_file uf on f.f_id=uf.f_id where uf.u_id=%lld and f.f_name='%s'",
            rq->m_userId,esc.c_str());
    m_psql->SelectMySql(szsql,3,lst);
    if(lst.size()<3){
        m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
        return;
    }
    string sFid=lst.front(); lst.pop_front();
    string sName=lst.front(); lst.pop_front();
    string sFcnt=lst.front(); lst.pop_front();
    long long fid=atoll(sFid.c_str());

    sprintf(szsql,"delete from user_file where u_id=%lld and f_id=%lld",rq->m_userId,fid);
    if(!m_psql->UpdateMySql(szsql)){
        m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
        return;
    }

    sprintf(szsql,"update file set f_count=f_count-1 where f_id=%lld",fid);
    m_psql->UpdateMySql(szsql);

    lst.clear();
    sprintf(szsql,"select f_count from file where f_id=%lld",fid);
    m_psql->SelectMySql(szsql,1,lst);
    if(lst.size()>=1){
        string sCnt=lst.front(); lst.pop_front();
        if(atoll(sCnt.c_str())<=0){
            char absPath[260]={0};
            sprintf(absPath,"%s%lld\\%s",m_szSystemPath,rq->m_userId,sName.c_str());
            remove(absPath);
            sprintf(szsql,"delete from file where f_id=%lld",fid);
            m_psql->UpdateMySql(szsql);
        }
    }
    rs.m_szResult=_deletefile_success;
    m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
}

void TCPKernel::downloadfileinforq(SOCKET sock, const char *szbuf)
{
    STRU_DOWNLOADFILEINFORQ *rq=(STRU_DOWNLOADFILEINFORQ*)szbuf;
    STRU_DOWNLOADFILEINFORS rs;
    rs.m_szResult=_downloadfile_notfound;
    rs.m_fileID=0;
    rs.m_fileSize=0;
    rs.m_pos=0;
    rs.m_szFileName[0]=0;
    std::string esc=escapeSql(rq->m_szFileName);
    if(esc.empty()){
        m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
        return;
    }
    char szsql[SQLLINE]={0};
    list<string> lst;
    sprintf(szsql,"select f.f_id, f.f_size, f.f_name from file f inner join user_file uf on f.f_id=uf.f_id where uf.u_id=%lld and f.f_name='%s'",
            rq->UserId,esc.c_str());
    m_psql->SelectMySql(szsql,3,lst);
    if(lst.size()<3){
        m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
        return;
    }
    string sid=lst.front(); lst.pop_front();
    string ssize=lst.front(); lst.pop_front();
    string sname=lst.front(); lst.pop_front();
    rs.m_fileID=atoll(sid.c_str());
    rs.m_fileSize=atoll(ssize.c_str());
    std::strncpy(rs.m_szFileName,sname.c_str(),MAXSIZE-1);
    rs.m_szFileName[MAXSIZE-1]=0;
    rs.m_pos=0;
    rs.m_szResult=_downloadfile_ok;
    m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
}

void TCPKernel::downloadfileblockrq(SOCKET sock, const char *szbuf)
{
    STRU_DOWNLOADFILEBLOCKRQ *rq=(STRU_DOWNLOADFILEBLOCKRQ*)szbuf;
    STRU_DOWNLOADFILEBLOCKRS rs;
    rs.m_fileID=rq->m_fileID;
    rs.m_filebocksize=0;
    rs.m_isLast=1;
    char szsql[SQLLINE]={0};
    list<string> lst;
    sprintf(szsql,"select f.f_name, f.f_size from file f inner join user_file uf on f.f_id=uf.f_id where uf.u_id=%lld and f.f_id=%lld",
            rq->UserId,rq->m_fileID);
    m_psql->SelectMySql(szsql,2,lst);
    if(lst.size()<2){
        m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
        return;
    }
    string fileName=lst.front(); lst.pop_front();
    string ssize=lst.front(); lst.pop_front();
    long long total=atoll(ssize.c_str());
    char absPath[260]={0};
    sprintf(absPath,"%s%lld\\%s",m_szSystemPath,rq->UserId,fileName.c_str());
    FILE *fp=fopen(absPath,"rb");
    if(!fp){
        m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
        return;
    }
#if defined(_WIN32)
    _fseeki64(fp,(__int64)rq->m_pos,SEEK_SET);
#else
    fseeko(fp,(off_t)rq->m_pos,SEEK_SET);
#endif
    int n=int(fread(rs.m_szFileContent,1,MAXFILECONTENT,fp));
    fclose(fp);
    rs.m_filebocksize=n;
    long long nextpos=rq->m_pos+n;
    rs.m_isLast=(n<=0||nextpos>=total)?1:0;
    m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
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
    sprintf(szsql,"select u_id,f_id from myview where f_MD5 ='%s' and f_name='%s'",psu->m_szFileMD5,psu->m_fileInfo.m_szFileName);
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
                    su.m_szResult=_uploadfile_resume;
                    break;

                }
                ite++;
            }



        }
        else
        {
            //1.1.3别人传过，服务器本身就有--秒传，记录信息，做文件映射，文件引用数+1
            su.m_szResult=_uploadfile_flash;
            sprintf(szsql,"update file set f_count=f_count+1 where f_MD5='%s' and f_name='%s'",psu->m_szFileMD5,psu->m_fileInfo.m_szFileName);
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

        sprintf(szfilePath,"%s%lld\\%s",m_szSystemPath,psu->UserId,psu->m_fileInfo.m_szFileName);

        FILE* pfile=fopen(szfilePath,"wb");

        sprintf(szsql,"insert into file(f_name,f_size,f_uploadtime,f_MD5,f_path) values('%s',%lld,'%s','%s','%s')",
                psu->m_fileInfo.m_szFileName,psu->m_fileInfo.m_filesize,psu->m_fileInfo.m_szFileUploadTime,psu->m_szFileMD5,psu->m_fileInfo.m_szFileName);

        if(m_psql->UpdateMySql(szsql))
        {
            //找到文件id
            sprintf(szsql,"select f_id from file where f_MD5='%s' and f_name='%s';",psu->m_szFileMD5,psu->m_fileInfo.m_szFileName);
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
    if(!p||!p->m_pfile)
        return;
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
    sprintf(szsql,"select u_id,u_password from user where u_name='%s' and u_tel=%lld",psl->m_szName,psl->m_tel);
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
    STRU_REGISTERRS sr;
    sr.m_szResult=_register_err;
    sprintf(szsql,"insert into user(u_name,u_tel,u_password) values('%s',%lld,'%s')",
            psr->m_szName,psr->m_tel,psr->m_szPassword);
    if(m_psql->UpdateMySql(szsql)){
        const unsigned long long newId = m_psql->lastInsertId();
        if(newId > 0)
        {
            sr.m_szResult=_register_success;
            sprintf(szPath,"%s%llu",m_szSystemPath,newId);
            CreateDirectoryA(szPath,0);
        }
    }
    //将用户信息写入数据库
    //发送信息
    m_pserver->sendData(sock,(const char*)&sr,sizeof(sr));
}

std::string TCPKernel::makeShareCode()
{
    static const char alphabet[] = "23456789ABCDEFGHJKLMNPQRSTUVWXYZ";
    static std::mt19937 rng((unsigned)std::time(nullptr));
    std::uniform_int_distribution<int> dist(0, int(sizeof(alphabet)-2));

    std::lock_guard<std::mutex> lk(m_shareMutex);
    for(int t=0; t<200; ++t){
        std::string code;
        code.reserve(6);
        for(int i=0; i<6; ++i)
            code.push_back(alphabet[dist(rng)]);
        if(m_mapShareCodeToFileId.find(code)==m_mapShareCodeToFileId.end())
            return code;
    }
    return std::to_string((long long)std::time(nullptr));
}

void TCPKernel::sharefilerq(SOCKET sock, const char *szbuf)
{
    STRU_SHAREFILERQ *rq=(STRU_SHAREFILERQ*)szbuf;
    STRU_SHAREFILERS rs;
    std::string esc=escapeSql(rq->m_szFileName);
    if(esc.empty()){
        m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
        return;
    }

    char szsql[SQLLINE]={0};
    list<string> lst;
    sprintf(szsql,"select f.f_id from file f inner join user_file uf on f.f_id=uf.f_id where uf.u_id=%lld and f.f_name='%s'",
            rq->m_userId,esc.c_str());
    m_psql->SelectMySql(szsql,1,lst);
    if(lst.empty()){
        rs.m_szResult=_sharefile_notfound;
        m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
        return;
    }

    const long long fid=atoll(lst.front().c_str());
    const std::string code=makeShareCode();
    {
        std::lock_guard<std::mutex> lk(m_shareMutex);
        m_mapShareCodeToFileId[code]=fid;
        m_mapShareCodeOwner[code]=rq->m_userId;
    }

    rs.m_szResult=_sharefile_success;
    std::memset(rs.m_szShareCode,0,sizeof(rs.m_szShareCode));
    std::strncpy(rs.m_szShareCode,code.c_str(),MAXSIZE-1);
    m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
}

void TCPKernel::getfilerq(SOCKET sock, const char *szbuf)
{
    STRU_GETFILERQ *rq=(STRU_GETFILERQ*)szbuf;
    STRU_GETFILERS rs;
    const std::string code=normalizeShareCode(rq->m_szShareCode);
    if(code.empty()){
        rs.m_szResult=_getfile_code_invalid;
        m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
        return;
    }

    long long fid=0;
    long long ownerId=0;
    {
        std::lock_guard<std::mutex> lk(m_shareMutex);
        auto it=m_mapShareCodeToFileId.find(code);
        if(it==m_mapShareCodeToFileId.end()){
            rs.m_szResult=_getfile_code_invalid;
            m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
            return;
        }
        fid=it->second;
        ownerId=m_mapShareCodeOwner[code];
    }

    char szsql[SQLLINE]={0};
    list<string> lst;
    sprintf(szsql,"select f_name from file where f_id=%lld",fid);
    m_psql->SelectMySql(szsql,1,lst);
    if(lst.empty()){
        rs.m_szResult=_getfile_fail;
        m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
        return;
    }
    const std::string fileName=lst.front();
    std::memset(rs.m_szFileName,0,sizeof(rs.m_szFileName));
    std::strncpy(rs.m_szFileName,fileName.c_str(),MAXSIZE-1);

    if(ownerId==rq->m_userId){
        rs.m_szResult=_getfile_already_owned;
        m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
        return;
    }

    lst.clear();
    sprintf(szsql,"select num from user_file where u_id=%lld and f_id=%lld",rq->m_userId,fid);
    m_psql->SelectMySql(szsql,1,lst);
    if(!lst.empty()){
        rs.m_szResult=_getfile_already_owned;
        m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
        return;
    }

    sprintf(szsql,"insert into user_file(u_id,f_id) values(%lld,%lld)",rq->m_userId,fid);
    if(!m_psql->UpdateMySql(szsql)){
        rs.m_szResult=_getfile_fail;
        m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
        return;
    }
    sprintf(szsql,"update file set f_count=f_count+1 where f_id=%lld",fid);
    m_psql->UpdateMySql(szsql);

    rs.m_szResult=_getfile_success;
    m_pserver->sendData(sock,(const char*)&rs,sizeof(rs));
}


