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
        break;
    case _default_protocol_uploadfileinfo_rs:
        emit signal_uploadfileinfors((STRU_UPLOADFILEINFORS*)szbuf);
        break;
    case _default_protocol_searchfile_rs:
        emit signal_getfilelistrs((STRU_GETFILELISTRS*)szbuf);
        break;
    case _default_protocol_deletefile_rs:
        emit signal_deletefilers((STRU_DELETEFILERS*)szbuf);
        break;
    case _default_protocol_downloadfileinfo_rs:
        emit signal_downloadfileinfors((STRU_DOWNLOADFILEINFORS*)szbuf);
        break;
    case _default_protocol_downloadfileblock_rs:
        emit signal_downloadfileblockrs((STRU_DOWNLOADFILEBLOCKRS*)szbuf);
        break;
    case _default_protocol_sharefile_rs:
        emit signal_sharefilers((STRU_SHAREFILERS*)szbuf);
        break;
    case _default_protocol_getfile_rs:
        emit signal_getfilers((STRU_GETFILERS*)szbuf);
        break;
    default:
        break;
    }
}
