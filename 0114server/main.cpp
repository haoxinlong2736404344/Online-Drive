#include <QCoreApplication>
#include"kernel/tcpkernel.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    IKernel* p=TCPKernel::getkernel();
    if(p->open())
    {
        printf("server is running\n");
    }
    else
    {
        printf("server is not running\n");
    }

    // text
    // STRU_LOGINRQ sr;
    // strcpy(sr.m_szName,"text1");
    // sr.m_tel=12345678301;
    // strcpy(sr.m_szPassword,"123456");
    // p->dealData(0,(const char*)&sr,sizeof(sr));


    return a.exec();
}
