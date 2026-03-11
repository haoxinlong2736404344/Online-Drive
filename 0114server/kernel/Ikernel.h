#ifndef IKERNEL_H
#define IKERNEL_H


#include<WinSock2.h>

class IKernel
{
public:
    IKernel(){

    }
    virtual ~IKernel(){

    }

public:
    virtual bool open()=0;
    virtual void close()=0;

    virtual bool dealData(SOCKET sock,const char* szbuf,int nlen)=0;



};

#endif // IKERNEL_H
