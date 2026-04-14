#ifndef WIDGET_H
#define WIDGET_H

#include"Kernel/tcpkernel.h"
#include <QWidget>
#include"login.h"
#include<QIcon>
#include<QFileDialog>
#include<QDebug>
#include<QDateTime>
#include<QTime>
#include <memory>
#include <list>
#include <QFile>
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
    void slots_deletefilers(STRU_DELETEFILERS*);
    void slots_downloadfileinfors(STRU_DOWNLOADFILEINFORS*);
    void slots_downloadfileblockrs(STRU_DOWNLOADFILEBLOCKRS*);
    void slots_sharefilers(STRU_SHAREFILERS*);
    void slots_getfilers(STRU_GETFILERS*);


private slots:
    void on_pushButton_clicked();
    void on_pushButton_2_clicked();
    void on_pushButton_3_clicked();
    void on_pushButton_4_clicked();
    void on_pushButton_5_clicked();
    void on_pushButton_6_clicked();

private:
    QString currentSelectedFileName() const;
    void requestRefreshFileList();

    Ui::Widget *ui;
    TCPkernel *m_pKernel;
    Login* m_plogin;
    long long m_UserId;
    std::list<STRU_FILEINFO*> m_fileInformation;
    long long m_FileNum{0};

    std::unique_ptr<QFile> m_downloadFile;
    long long m_downloadWritten{0};
    long long m_downloadTotal{0};
    long long m_downloadFileId{0};
    bool m_downloadActive{false};
};
#endif // WIDGET_H
