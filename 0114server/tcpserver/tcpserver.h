#ifndef TCPSERVER_H
#define TCPSERVER_H
#include <winsock2.h>
#include "INet.h"
#include <stdio.h>
#include <stdlib.h>
#include <thread>

#define MAXNUM  1024
class TCPServer:public INet
{
public:
    TCPServer();
    ~TCPServer();
public:
    bool initNetWork(const char *szip ="127.0.0.1",short nport=8899);
    void uninitNetWork(const char* szerr = "");
    bool recvData(SOCKET );
    bool sendData(SOCKET sock,const char* szbuf,int nlen);

public:
    static void threadAccept(void*);
    static void threadRecv(void*,SOCKET);
private:
    SOCKET m_socklisten;
    bool   m_bFlagQuit;
    std::thread m_arythread[MAXNUM];
    int m_nThreadNum;

};

#endif // TCPSERVER_H
