#ifndef INET_H
#define INET_H

#include<WinSock2.h>

class INet
{
public:
    INet(){

    }
    virtual ~INet(){

    }

public:
    virtual bool initNetWork(const char *szip="127.0.01",short nport=8899)=0;
    virtual void uninitNetWork(const char* szerr = "")=0;
    virtual bool recvData(SOCKET )=0;
    virtual bool sendData(SOCKET sock,const char* szbuf,int nlen)=0;



};


#endif // INET_H
