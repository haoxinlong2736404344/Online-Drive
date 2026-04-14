#ifndef SERVER_0114_ONLINEDRIVE_PACKEF_H
#define SERVER_0114_ONLINEDRIVE_PACKEF_H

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
// Protocol structs: flat layout (char m_ntype first), same binary layout as old MSVC base+derived.
//注册
struct STRU_REGISTERRQ{
    char m_ntype;
    long long m_tel;
    char m_szName[MAXSIZE];
    char m_szPassword[MAXSIZE];
    STRU_REGISTERRQ(){
        m_ntype = _default_protocol_register_rq;
    }
};
struct STRU_REGISTERRS{
    char m_ntype;
    char m_szResult;
    STRU_REGISTERRS(){
        m_ntype = _default_protocol_register_rs;
    }
};
//登录
struct STRU_LOGINRQ{
    char m_ntype;
    char m_szName[MAXSIZE];
    long long m_tel;
    char m_szPassword[MAXSIZE];
    STRU_LOGINRQ(){
        m_ntype = _default_protocol_login_rq;
    }
};
struct STRU_LOGINRS{
    char m_ntype;
    long long m_userId;
    char m_szResult;
    STRU_LOGINRS(){
        m_ntype = _default_protocol_login_rs;
    }
};
//获取文件列表
struct STRU_GETFILELISTRQ{
    char m_ntype;
    long long m_userId;
    STRU_GETFILELISTRQ(){
        m_ntype = _default_protocol_getfilelist_rq;
    }
};
struct PACK_FILEINFO{
    char m_szFileName[MAXSIZE];
    long long m_filesize;
    char m_szFileUploadTime[MAXSIZE];
};
struct STRU_GETFILELISTRS{
    char m_ntype;
    PACK_FILEINFO m_aryFileInfo[MAXSIZE];
    int  m_nFileNum;
    STRU_GETFILELISTRS(){
        m_ntype = _default_protocol_getfilelist_rs;
    }
};
//上传文件
struct STRU_UPLOADFILEINFORQ{
    char m_ntype;
    long long UserId;
    PACK_FILEINFO m_fileInfo;
    char     m_szFileMD5[MAXSIZE];
    STRU_UPLOADFILEINFORQ(){
        m_ntype = _default_protocol_uploadfileinfo_rq;
    }
};
#define  _uploadfile_normal     0    // normal upload
#define  _uploadfile_resume     1    // resume (renamed: avoid substring "continue")
#define  _uploadfile_flash      2    // instant
#define  _uploadfile_isuploaded 3    // already uploaded

struct STRU_UPLOADFILEINFORS{
    char m_ntype;
    char     m_szFileName[MAXSIZE];
    char     m_szFileMD5[MAXSIZE];
    long long m_fileID;   //文件的Id
    long     m_pos; //文件传输位置
    char m_szResult;
    STRU_UPLOADFILEINFORS(){
        m_ntype = _default_protocol_uploadfileinfo_rs;
    }
};
#define MAXFILECONTENT   4096
struct STRU_UPLOADFILEBLOCKRQ{
    char m_ntype;
    long long UserId;
    long long m_fileID;   //文件的Id
    char  m_szFileContent[MAXFILECONTENT];
    long m_filebocksize;
    STRU_UPLOADFILEBLOCKRQ(){
        m_ntype = _default_protocol_uploadfileblock_rq;
    }
};

// Search request (response uses STRU_GETFILELISTRS layout, different m_ntype only)
struct STRU_SEARCHFILERQ{
    char m_ntype;
    long long m_userId;
    char m_szKeyword[MAXSIZE];
    STRU_SEARCHFILERQ(){
        m_ntype = _default_protocol_searchfile_rq;
    }
};

// 删除
#define _deletefile_fail 0
#define _deletefile_success 1
struct STRU_DELETEFILERQ{
    char m_ntype;
    long long m_userId;
    char m_szFileName[MAXSIZE];
    STRU_DELETEFILERQ(){
        m_ntype = _default_protocol_deletefile_rq;
    }
};
struct STRU_DELETEFILERS{
    char m_ntype;
    char m_szResult;
    STRU_DELETEFILERS(){
        m_ntype = _default_protocol_deletefile_rs;
    }
};

// 下载
#define _downloadfile_ok 0
#define _downloadfile_notfound 1
#define _downloadfile_denied 2
struct STRU_DOWNLOADFILEINFORQ{
    char m_ntype;
    long long UserId;
    char m_szFileName[MAXSIZE];
    STRU_DOWNLOADFILEINFORQ(){
        m_ntype = _default_protocol_downloadfileinfo_rq;
    }
};
struct STRU_DOWNLOADFILEINFORS{
    char m_ntype;
    char m_szResult;
    long long m_fileID;
    long long m_fileSize;
    long long m_pos;
    char m_szFileName[MAXSIZE];
    STRU_DOWNLOADFILEINFORS(){
        m_ntype = _default_protocol_downloadfileinfo_rs;
    }
};
struct STRU_DOWNLOADFILEBLOCKRQ{
    char m_ntype;
    long long UserId;
    long long m_fileID;
    long long m_pos;
    STRU_DOWNLOADFILEBLOCKRQ(){
        m_ntype = _default_protocol_downloadfileblock_rq;
    }
};
struct STRU_DOWNLOADFILEBLOCKRS{
    char m_ntype;
    long long m_fileID;
    long m_filebocksize;
    char m_szFileContent[MAXFILECONTENT];
    char m_isLast;
    STRU_DOWNLOADFILEBLOCKRS(){
        m_ntype = _default_protocol_downloadfileblock_rs;
    }
};

// 分享
#define _sharefile_fail 0
#define _sharefile_success 1
#define _sharefile_notfound 2
struct STRU_SHAREFILERQ{
    char m_ntype;
    long long m_userId;
    char m_szFileName[MAXSIZE];
    STRU_SHAREFILERQ(){
        m_ntype = _default_protocol_sharefile_rq;
    }
};
struct STRU_SHAREFILERS{
    char m_ntype;
    char m_szResult;
    char m_szShareCode[MAXSIZE];
    STRU_SHAREFILERS(){
        m_ntype = _default_protocol_sharefile_rs;
        m_szResult = _sharefile_fail;
        m_szShareCode[0] = 0;
    }
};

// 提取
#define _getfile_fail 0
#define _getfile_success 1
#define _getfile_code_invalid 2
#define _getfile_already_owned 3
struct STRU_GETFILERQ{
    char m_ntype;
    long long m_userId;
    char m_szShareCode[MAXSIZE];
    STRU_GETFILERQ(){
        m_ntype = _default_protocol_getfile_rq;
    }
};
struct STRU_GETFILERS{
    char m_ntype;
    char m_szResult;
    char m_szFileName[MAXSIZE];
    STRU_GETFILERS(){
        m_ntype = _default_protocol_getfile_rs;
        m_szResult = _getfile_fail;
        m_szFileName[0] = 0;
    }
};


#endif // SERVER_0114_ONLINEDRIVE_PACKEF_H
