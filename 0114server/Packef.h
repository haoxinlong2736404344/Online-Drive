#ifndef PACKDEF_H
#define PACKDEF_H

#define _default_protocol_base  1
//注册
#define _default_protocol_register_rq    _default_protocol_base +1
#define _default_protocol_register_rs    _default_protocol_base +2
//登录
#define _default_protocol_login_rq    _default_protocol_base +3
#define _default_protocol_login_rs    _default_protocol_base +4
//获取文件列表
#define _default_protocol_getfilelist_rq    _default_protocol_base +5
#define _default_protocol_getfilelist_rs    _default_protocol_base +6
//上传文件
#define _default_protocol_uploadfileinfo_rq    _default_protocol_base +7
#define _default_protocol_uploadfileinfo_rs    _default_protocol_base +8

#define _default_protocol_uploadfileblock_rq    _default_protocol_base +9
#define _default_protocol_uploadfileblock_rs    _default_protocol_base +10
//下载文件
#define _default_protocol_downloadfileinfo_rq    _default_protocol_base +11
#define _default_protocol_downloadfileinfo_rs    _default_protocol_base +12

#define _default_protocol_downloadfileblock_rq    _default_protocol_base +13
#define _default_protocol_downloadfileblock_rs    _default_protocol_base +14
//搜索文件
#define _default_protocol_searchfile_rq    _default_protocol_base +15
#define _default_protocol_searchfile_rs    _default_protocol_base +16
//删除文件
#define _default_protocol_deletefile_rq    _default_protocol_base +17
#define _default_protocol_deletefile_rs    _default_protocol_base +18
//分享
#define _default_protocol_sharefile_rq    _default_protocol_base +19
#define _default_protocol_sharefile_rs    _default_protocol_base +20
//提取
#define _default_protocol_getfile_rq    _default_protocol_base +21
#define _default_protocol_getfile_rs    _default_protocol_base +22
//注册表示
#define _register_err     0
#define _register_success  1

#define _login_usernoexists 0
#define _login_user_password_err 1
#define _login_user_success 2

#define MAXSIZE  45
#define SQLLINE 300
//协议包
struct STRUBASE {
    char m_ntype;
};
//注册
struct STRU_REGISTERRQ:public STRUBASE{
    STRU_REGISTERRQ(){
        m_ntype = _default_protocol_register_rq;
    }
    long long m_tel;
    char m_szName[MAXSIZE];
    char m_szPassword[MAXSIZE];
};
struct STRU_REGISTERRS:public STRUBASE{
    STRU_REGISTERRS(){
        m_ntype = _default_protocol_register_rs;
    }
    char m_szResult;
};
//登录
struct STRU_LOGINRQ:public STRUBASE{
    STRU_LOGINRQ(){
        m_ntype = _default_protocol_login_rq;
    }
    char m_szName[MAXSIZE];
    long long m_tel;
    char m_szPassword[MAXSIZE];
};
struct STRU_LOGINRS:public STRUBASE{
    STRU_LOGINRS(){
        m_ntype = _default_protocol_login_rs;
    }
    long long m_userId;
    char m_szResult;
};
//获取文件列表
struct STRU_GETFILELISTRQ:public STRUBASE{
    STRU_GETFILELISTRQ(){
        m_ntype = _default_protocol_getfilelist_rq;
    }
    long long m_userId;
};
struct FILEINFO{
    char m_szFileName[MAXSIZE];
    long long m_filesize;
    char m_szFileUploadTime[MAXSIZE];
};
struct STRU_GETFILELISTRS:public STRUBASE{
    STRU_GETFILELISTRS(){
        m_ntype = _default_protocol_getfilelist_rs;
    }
    FILEINFO m_aryFileInfo[MAXSIZE];
    int  m_nFileNum;
};
//上传文件
struct STRU_UPLOADFILEINFORQ:public STRUBASE{
    STRU_UPLOADFILEINFORQ(){
        m_ntype = _default_protocol_uploadfileinfo_rq;
    }
    long long UserId;
    FILEINFO m_fileInfo;
    char     m_szFileMD5[MAXSIZE];
};
#define  _uploadfile_normal     0    //正常传文件
#define  _uploadfile_continue   1    //断点续传文件
#define  _uploadfile_flash      2    //秒传文件
#define  _uploadfile_isuploaded 3  //被上传过了

struct STRU_UPLOADFILEINFORS:public STRUBASE{
    STRU_UPLOADFILEINFORS(){
        m_ntype = _default_protocol_uploadfileinfo_rs;
    }
    char     m_szFileName[MAXSIZE];
    char     m_szFileMD5[MAXSIZE];
    long long m_fileID;   //文件的Id
    long     m_pos; //文件传输位置
    char m_szResult;
};
#define MAXFILECONTENT   4096
struct STRU_UPLOADFILEBLOCKRQ:public STRUBASE{
    STRU_UPLOADFILEBLOCKRQ(){
        m_ntype = _default_protocol_uploadfileblock_rq;
    }
    long long UserId;
    long long m_fileID;   //文件的Id
    char  m_szFileContent[MAXFILECONTENT];
    long m_filebocksize;
};




#endif // PACKDEF_H
