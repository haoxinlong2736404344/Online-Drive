#ifndef TCPCLIENT_H
#define TCPCLIENT_H
#include <winsock2.h>
#include <stdio.h>
#include <stdlib.h>
#include <thread>
#include"INet.h"
#include"Kernel/IKernel.h"

class TCPClient:public INet
{
public:
    TCPClient(IKernel* p);
    ~TCPClient();
public:
    bool initNetWork(const char* szip = "127.0.0.1",short nport = 8899);
    void uninitNetWork(const char* szerr="");
    bool sendData(const char*szbuf,int nlen );
    void recvData();
public:
    static void threadRecv(TCPClient*);
private:
    SOCKET m_sockclient;
    bool   m_bFlagQuit;
    IKernel* m_pkernel;
};

#endif // TCPCLIENT_H
