#include "tcpkernel.h"

TCPkernel::TCPkernel(QObject *parent)
    : QObject{parent}
{
    m_pNet=new TCPClient(this);
}

TCPkernel::~TCPkernel()
{
    delete m_pNet;
}

bool TCPkernel::connectServer(const char *szip, short nport)
{
    if(!m_pNet->initNetWork(szip,nport))return false;
    return true;
}

void TCPkernel::disconnectServer(const char *szerr)
{
    m_pNet->uninitNetWork(szerr);
}

bool TCPkernel::sendData(const char *szbuf, int nlen)
{
    if(!m_pNet->sendData(szbuf,nlen))return false;
    return true;
}

void TCPkernel::dealData(const char *szbuf)
{
    switch (*szbuf) {
    case _default_protocol_register_rs:
        emit signal_registers((STRU_REGISTERRS*)szbuf);
        break;
    case _default_protocol_login_rs:
        emit signal_loginrs((STRU_LOGINRS*)szbuf);
        break;
    case _default_protocol_getfilelist_rs:
        emit signal_getfilelistrs((STRU_GETFILELISTRS*)szbuf);
    case _default_protocol_uploadfileinfo_rs:
        emit signal_uploadfileinfors((STRU_UPLOADFILEINFORS*)szbuf);
    default:
        break;
    }
}
