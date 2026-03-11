#ifndef TCPKERNEL_H
#define TCPKERNEL_H
#include "Ikernel.h"
#include"tcpserver/tcpserver.h"
#include"MySQL/CMySql.h"
#include"Packef.h"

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

private:
    INet* m_pserver;
    CMySql* m_psql;
    static IKernel *m_pkernel;
    char m_szSystemPath[260];
    std::list<STRU_FILEINFO*> m_lstFileInfo;
};

#endif // TCPKERNEL_H
