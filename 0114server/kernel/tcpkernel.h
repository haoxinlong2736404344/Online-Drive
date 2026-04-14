#ifndef TCPKERNEL_H
#define TCPKERNEL_H

#include "Ikernel.h"
#include"tcpserver/tcpserver.h"
#include"MySQL/CMySql.h"
#include<unordered_map>
#include<mutex>
#include<string>

struct STRU_FILEINFO{
    FILE *m_pfile;
    long long m_filepos;
    long long m_filesize;
    long long m_fileid;
    long long m_userid;
};

class TCPKernel:public IKernel
{
public:
    TCPKernel();
    virtual ~TCPKernel();

public:
    virtual bool open();
    virtual void close();

    virtual bool dealData(SOCKET sock,const char* szbuf,int nlen);

public:
    //单列模式 ： 懒汉模式   饿汉模式
    static IKernel* getkernel(){
       // if(m_pkernel)
            // m_pkernel=new TCPKernel;

        return m_pkernel;
    }
public:
    void registerrq(SOCKET sock,const char *szbuf);
    void loginrq(SOCKET sock,const char *szbuf);
    void getfilelistrq(SOCKET sock,const char *szbuf);
    void uploadfilelistrq(SOCKET sock,const char *szbuf);
    void uploadfileblockrq(SOCKET sock,const char *szbuf);
    void searchfilerq(SOCKET sock,const char *szbuf);
    void deletefilerq(SOCKET sock,const char *szbuf);
    void downloadfileinforq(SOCKET sock,const char *szbuf);
    void downloadfileblockrq(SOCKET sock,const char *szbuf);
    void sharefilerq(SOCKET sock,const char *szbuf);
    void getfilerq(SOCKET sock,const char *szbuf);

private:
    std::string makeShareCode();
    INet* m_pserver;
    CMySql* m_psql;
    static IKernel *m_pkernel;
    char m_szSystemPath[260];
    std::list<STRU_FILEINFO*> m_lstFileInfo;
    std::unordered_map<std::string, long long> m_mapShareCodeToFileId;
    std::unordered_map<std::string, long long> m_mapShareCodeOwner;
    std::mutex m_shareMutex;
};

#endif // TCPKERNEL_H
