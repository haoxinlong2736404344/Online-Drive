#include "tcpserver.h"
#include"kernel/tcpkernel.h"

TCPServer::TCPServer()
{
    m_bFlagQuit = true;
    m_nThreadNum = 0;
}

TCPServer::~TCPServer()
{

}

bool TCPServer::initNetWork(const char *szip, short nport)
{
    WORD wVersionRequested;
    WSADATA wsaData;
    int err;

    /* Use the MAKEWORD(lowbyte, highbyte) macro declared in Windef.h */
    wVersionRequested = MAKEWORD(2, 2);

    err = WSAStartup(wVersionRequested, &wsaData);
    if (err != 0) {
        /* Tell the user that we could not find a usable */
        /* Winsock DLL.                                  */
        printf("WSAStartup failed with error: %d\n", err);
        return false;
    }

    /* Confirm that the WinSock DLL supports 2.2.*/
    /* Note that if the DLL supports versions greater    */
    /* than 2.2 in addition to 2.2, it will still return */
    /* 2.2 in wVersion since that is the version we      */
    /* requested.                                        */

    if (LOBYTE(wsaData.wVersion) != 2 || HIBYTE(wsaData.wVersion) != 2) {
        /* Tell the user that we could not find a usable */
        /* WinSock DLL.                                  */
        uninitNetWork("Could not find a usable version of Winsock.dll\n");
        return false;
    }
    else
        printf("The Winsock 2.2 dll was found okay\n");

    m_socklisten = socket(AF_INET,SOCK_STREAM,0);
    if(m_socklisten == INVALID_SOCKET){
        uninitNetWork("socket err\n");
        return false;
    }
    sockaddr_in  addrserver;
    addrserver.sin_family = AF_INET;
    addrserver.sin_addr.S_un.S_addr = inet_addr(szip);
    addrserver.sin_port= htons(nport);
    if(SOCKET_ERROR == bind(m_socklisten,(const sockaddr*)&addrserver,sizeof(sockaddr_in))){
        uninitNetWork("bind err\n");
        return false;
    }
    if(SOCKET_ERROR ==listen(m_socklisten,10)){
        uninitNetWork("listen err\n");
        return false;
    }
    //创建线程---接受连接 //函数地址， 向函数中传递的参数
    std::thread th(threadAccept,this);
   // th.join(); //主动阻塞回收
    th.detach(); //分离，系统回收
    return true;
}

void TCPServer::threadAccept(void* lpvoid){
    TCPServer *pthis = (TCPServer*)lpvoid;
    sockaddr_in addrclient;
    int nsize = sizeof(sockaddr_in);
    while(pthis->m_bFlagQuit){
        //阻塞  每调用一次，从挂起队列中取出一个客人
        SOCKET sockWaiter =  accept(pthis->m_socklisten,(sockaddr*)&addrclient,&nsize);
        printf("client ip:%s nport:%d\n",inet_ntoa(addrclient.sin_addr),addrclient.sin_port);
        //创建线程--- 接受数据recv
        pthis->m_arythread[pthis->m_nThreadNum++]= std::thread(threadRecv,pthis,sockWaiter);
    }

}

void TCPServer::threadRecv(void * lpvoid,SOCKET sock)
{
    TCPServer *pthis = (TCPServer*)lpvoid;
    while(pthis->m_bFlagQuit){
        if(!pthis->recvData(sock)){
            printf("client is gone\n");
            return;
        }

    }
}

bool TCPServer::recvData(SOCKET sockWaiter)
{
    char *pszbuf = NULL;
    int nsize;
    //1.接受的包大小
    int nreadnum = recv(sockWaiter,(char*)&nsize,sizeof(int),0);
    if(nreadnum <=0){
        //判断客户端是否下线
        if(GetLastError() == 10054){
            return false;
        }
    }
    pszbuf = new char[nsize];
    //2.接受包内容
    int offset = 0;
    while(nsize){
        int nreadnum =  recv(sockWaiter,pszbuf+offset,nsize,0); //100m
        if(nreadnum >0){
            offset += nreadnum; //100m
            nsize -= nreadnum; //0m

        }else if(GetLastError() == 10054){ //客户端下线
            return false;
        }
    }
    // printf("client say:%s\n",pszbuf);//todo
    TCPKernel::getkernel()->dealData(sockWaiter,pszbuf,offset);

    delete []pszbuf;
    pszbuf = NULL;

    return true;
}

void TCPServer::uninitNetWork(const char* szerr)
{
    m_bFlagQuit = false;
    for(int i =0; i <m_nThreadNum;i++){
        m_arythread[i].join();
    }
    printf(szerr);
    if(m_socklisten){
        closesocket(m_socklisten);
        m_socklisten =0;
    }
    WSACleanup();
}



bool TCPServer::sendData(SOCKET sock, const char *szbuf, int nlen)
{
    if(sock == INVALID_SOCKET || !szbuf|| nlen <=0 )
        return false;
    //包大小
    if(send(sock,(char*)&nlen,sizeof(int),0)<=0)
        return false;
    //包内容
    if(send(sock,szbuf,nlen,0)<=0)
        return false;
    return true;
}
