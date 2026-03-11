#ifndef IKERNEL_H
#define IKERNEL_H

class IKernel
{
public:
    IKernel(){};
    virtual ~IKernel(){};
public:
    virtual bool connectServer(const char* szip = "127.0.0.1",short nport = 8899)=0;
    virtual void disconnectServer(const char* szerr="")=0;
    virtual bool sendData(const char*szbuf,int nlen )=0;
    virtual void dealData(const char*szbuf)=0;
};


#endif // IKERNEL_H
