#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include"Kernel/tcpkernel.h"
#include"login.h"
#include<QIcon>
#include<QFileDialog>
#include<QDebug>
#include<QDateTime>
#include<QTime>
#include"md5.h"

struct STRU_FILEINFO{
    char m_szFileName[MAXSIZE];
    char m_szFilePath[260];
    char m_szFileMD5[MAXSIZE];
    char m_szFileUploadTime[MAXSIZE];
    long long m_filepos;
    long long m_filesize;
    long long m_fileid;
};

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget:public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
public slots:
    void slots_loginrs(STRU_LOGINRS*);
    void slots_getfilelistrs(STRU_GETFILELISTRS*);
    void slot_uploadfileinfors(STRU_UPLOADFILEINFORS*);


private slots:
    void on_pushButton_clicked();

private:
    Ui::Widget *ui;
    TCPkernel *m_pKernel;
    Login* m_plogin;
    long long m_UserId;
    std::list<STRU_FILEINFO*> m_fileInformation;
    long long m_FileNum;
};
#endif // WIDGET_H
