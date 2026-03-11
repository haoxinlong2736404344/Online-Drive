#include "tcpclient.h"

TCPClient::TCPClient(IKernel* p)
{
    m_bFlagQuit = true;
    m_pkernel=p;
}

TCPClient::~TCPClient()
{

}

bool TCPClient::initNetWork(const char *szip, short nport)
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


    if (LOBYTE(wsaData.wVersion) != 2 || HIBYTE(wsaData.wVersion) != 2) {
        /* Tell the user that we could not find a usable */
        /* WinSock DLL.                                  */
        uninitNetWork("Could not find a usable version of Winsock.dll\n");
        return false;
    }
    else
        printf("The Winsock 2.2 dll was found okay\n");

    m_sockclient = socket(AF_INET,SOCK_STREAM,0);
    if(m_sockclient == INVALID_SOCKET){
        uninitNetWork("socket err\n");
        return false;
    }
    sockaddr_in  addrserver;
    addrserver.sin_family = AF_INET;
    addrserver.sin_addr.S_un.S_addr =inet_addr(szip);
    addrserver.sin_port= htons(nport);
    if(SOCKET_ERROR == connect(m_sockclient,(const struct sockaddr*)&addrserver,sizeof(addrserver))){
        uninitNetWork("connect err\n");
        return false;
    }

    //创建线程---recv
    std::thread mythread = std::thread(threadRecv,this);
    mythread.detach();
    return true;
}
void TCPClient::threadRecv(TCPClient *pthis)
{
    while(pthis->m_bFlagQuit){
        pthis->recvData();
    }
}

void TCPClient::uninitNetWork(const char *szerr)
{
    printf(szerr);
    WSACleanup();
    if(m_sockclient){
        closesocket(m_sockclient);
        m_sockclient = 0;
    }
}

bool TCPClient::sendData(const char *szbuf, int nlen)
{
    if( !szbuf|| nlen <=0 )
        return false;
    //包大小
    if(send(m_sockclient,(char*)&nlen,sizeof(int),0)<=0)
        return false;
    //包内容
    if(send(m_sockclient,szbuf,nlen,0)<=0)
        return false;
    return true;
}

void TCPClient::recvData()
{
    char *pszbuf = NULL;
    int nsize;
    //1.接受的包大小
    recv(m_sockclient,(char*)&nsize,sizeof(int),0);

    pszbuf = new char[nsize];
    //2.接受包内容
    int offset = 0;
    while(nsize){
        int nreadnum =  recv(m_sockclient,pszbuf+offset,nsize,0); //100m
        if(nreadnum >0){
            offset += nreadnum; //100m
            nsize -= nreadnum; //0m

        }
    }
    // printf("server say:%s\n",pszbuf);//todo
    m_pkernel->dealData(pszbuf);

    delete []pszbuf;
    pszbuf = NULL;
}

