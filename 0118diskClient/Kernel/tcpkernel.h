#ifndef TCPKERNEL_H
#define TCPKERNEL_H

#include"Pakef.h"
#include <QObject>
#include"IKernel.h"
#include"tcpclient/tcpclient.h"

class TCPkernel : public QObject,public IKernel
{
    Q_OBJECT
public:
    explicit TCPkernel(QObject *parent = nullptr);
    ~TCPkernel();

    virtual bool connectServer(const char* szip = "127.0.0.1",short nport = 8899);
    virtual void disconnectServer(const char* szerr="");
    virtual bool sendData(const char*szbuf,int nlen );
    virtual void dealData(const char*szbuf);

signals:
    void signal_registers(STRU_REGISTERRS*);
    void signal_loginrs(STRU_LOGINRS*);
    void signal_getfilelistrs(STRU_GETFILELISTRS*);
    void signal_uploadfileinfors(STRU_UPLOADFILEINFORS*);
    void signal_deletefilers(STRU_DELETEFILERS*);
    void signal_downloadfileinfors(STRU_DOWNLOADFILEINFORS*);
    void signal_downloadfileblockrs(STRU_DOWNLOADFILEBLOCKRS*);
    void signal_sharefilers(STRU_SHAREFILERS*);
    void signal_getfilers(STRU_GETFILERS*);

private:
    INet* m_pNet;

};

#endif // TCPKERNEL_H
