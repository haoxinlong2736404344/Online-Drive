#include "widget.h"
#include "ui_widget.h"
#include <QMessageBox>
#include <QFileInfo>
#include <QAbstractItemView>
#include <QHeaderView>
#include <QInputDialog>
#include <QLineEdit>
#include <QApplication>
#include <QClipboard>
#include <cstring>
#include <cstdio>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    setWindowTitle(QStringLiteral("我的云盘"));
    m_pKernel=new TCPkernel;
    m_plogin=new Login;
    m_plogin->getIKernel(m_pKernel);
    m_UserId=0;

    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
    ui->tableWidget->setAlternatingRowColors(true);
    ui->tableWidget->setShowGrid(false);

    m_plogin->show();
    if(m_pKernel->connectServer()){
        printf("Sever is connect\n");
    }
    else
    {
        printf("Server is not connect");
    }

    connect((TCPkernel*)m_pKernel,&TCPkernel::signal_registers,m_plogin,&Login::slot_registers,Qt::BlockingQueuedConnection);
    connect((TCPkernel*)m_pKernel,&TCPkernel::signal_loginrs,this,&Widget::slots_loginrs,Qt::BlockingQueuedConnection);
    connect((TCPkernel*)m_pKernel,&TCPkernel::signal_getfilelistrs,this,&Widget::slots_getfilelistrs,Qt::BlockingQueuedConnection);
    connect((TCPkernel*)m_pKernel,&TCPkernel::signal_uploadfileinfors,this,&Widget::slot_uploadfileinfors,Qt::BlockingQueuedConnection);
    connect((TCPkernel*)m_pKernel,&TCPkernel::signal_deletefilers,this,&Widget::slots_deletefilers,Qt::BlockingQueuedConnection);
    connect((TCPkernel*)m_pKernel,&TCPkernel::signal_downloadfileinfors,this,&Widget::slots_downloadfileinfors,Qt::BlockingQueuedConnection);
    connect((TCPkernel*)m_pKernel,&TCPkernel::signal_downloadfileblockrs,this,&Widget::slots_downloadfileblockrs,Qt::BlockingQueuedConnection);
    connect((TCPkernel*)m_pKernel,&TCPkernel::signal_sharefilers,this,&Widget::slots_sharefilers,Qt::BlockingQueuedConnection);
    connect((TCPkernel*)m_pKernel,&TCPkernel::signal_getfilers,this,&Widget::slots_getfilers,Qt::BlockingQueuedConnection);


}

Widget::~Widget()
{
    m_downloadFile.reset();
    delete ui;
    delete m_pKernel;
    delete m_plogin;
}

QString Widget::currentSelectedFileName() const
{
    const int r=ui->tableWidget->currentRow();
    if(r<0)
        return QString();
    const QTableWidgetItem *it=ui->tableWidget->item(r,0);
    if(!it)
        return QString();
    return it->text();
}

void Widget::requestRefreshFileList()
{
    if(m_UserId<=0)
        return;
    STRU_GETFILELISTRQ sq;
    sq.m_userId=m_UserId;
    m_pKernel->sendData(reinterpret_cast<const char*>(&sq),sizeof(sq));
}

//登录槽函数
void Widget::slots_loginrs(STRU_LOGINRS *pzrs)
{
    if(pzrs->m_szResult ==_login_user_password_err)
    {
        QMessageBox::warning(this,QStringLiteral("登录"),QStringLiteral("密码错误，请重试。"));
        return;
    }
    if(pzrs->m_szResult==_login_user_success)
    {
        m_plogin->hide();
        this->show();
        m_UserId=pzrs->m_userId;
        STRU_GETFILELISTRQ sq;
        sq.m_userId=m_UserId;
        m_pKernel->sendData((const char*)&sq,sizeof(sq));
        return;
    }
    QMessageBox::information(this,QStringLiteral("登录"),QStringLiteral("用户不存在，请先注册。"));
}

//获取文件列表
void Widget::slots_getfilelistrs(STRU_GETFILELISTRS *pzrs)
{
    QTableWidgetItem* pItem;
    QString str;
    ui->tableWidget->clearContents();
    m_FileNum=pzrs->m_nFileNum;
    ui->tableWidget->setRowCount(qMax(0, pzrs->m_nFileNum));
    for(int i=0;i<pzrs->m_nFileNum;i++)
    {
        pItem=new QTableWidgetItem(QIcon(":/file.jpg"),QString::fromUtf8(pzrs->m_aryFileInfo[i].m_szFileName));
        ui->tableWidget->setItem(i,0,pItem);
        str=QString::number(pzrs->m_aryFileInfo[i].m_filesize);
        pItem=new QTableWidgetItem(str);
        ui->tableWidget->setItem(i,1,pItem);

        pItem=new QTableWidgetItem(QString::fromUtf8(pzrs->m_aryFileInfo[i].m_szFileUploadTime));
        ui->tableWidget->setItem(i,2,pItem);
    }
}

//上传文件槽函数
void Widget::slot_uploadfileinfors(STRU_UPLOADFILEINFORS *psu)
{
    STRU_FILEINFO* p=nullptr;
    for(auto ite=m_fileInformation.begin();ite!=m_fileInformation.end();++ite)
    {
        if(0==strcmp(psu->m_szFileMD5,(*ite)->m_szFileMD5)&&0==strcmp(psu->m_szFileName,(*ite)->m_szFileName))
        {
            p=*ite;
            m_fileInformation.erase(ite);
            break;
        }
    }
    if(!p)
        return;

    switch (psu->m_szResult) {
    case _uploadfile_isuploaded:
        QMessageBox::information(this,QStringLiteral("上传"),QStringLiteral("该文件已经上传过。"));
        delete p;
        return;
    case _uploadfile_flash:
        break;
    case _uploadfile_resume:
    case _uploadfile_normal:
        {
            STRU_UPLOADFILEBLOCKRQ su{};
            su.UserId=m_UserId;
            su.m_fileID=psu->m_fileID;
            QFile localFile(QString::fromUtf8(p->m_szFilePath));
            if(!localFile.open(QIODevice::ReadOnly))
            {
                QMessageBox::warning(this,QStringLiteral("上传"),QStringLiteral("无法打开本地文件。"));
                delete p;
                return;
            }
            if(psu->m_pos>0)
                localFile.seek(psu->m_pos);
            while(1)
            {
                const qint64 nreadnum=localFile.read(su.m_szFileContent,sizeof(su.m_szFileContent));
                if(nreadnum>0)
                {
                    su.m_filebocksize=int(nreadnum);
                    m_pKernel->sendData(reinterpret_cast<const char*>(&su),sizeof(su));
                }
                else
                    break;
            }
            localFile.close();
        }
        break;
    default:
        delete p;
        return;
    }

    const int row=m_FileNum;
    if(row>=ui->tableWidget->rowCount())
        ui->tableWidget->setRowCount(row+1);

    QTableWidgetItem* pItem;
    QString str;
    pItem=new QTableWidgetItem(QIcon(":/file.jpg"),QString::fromUtf8(psu->m_szFileName));
    ui->tableWidget->setItem(row,0,pItem);
    str=QString::number(p->m_filesize);
    pItem=new QTableWidgetItem(str);
    ui->tableWidget->setItem(row,1,pItem);

    pItem=new QTableWidgetItem(QString::fromUtf8(p->m_szFileUploadTime));
    ui->tableWidget->setItem(row,2,pItem);
    ++m_FileNum;
    delete p;
    QMessageBox::information(this,QStringLiteral("文件"),QStringLiteral("文件上传成功。"));
    requestRefreshFileList();
}



//MD_5算法
string FileDigest(QString filename) {

    QFile file(filename);

    file.open(QIODevice::ReadOnly);
    if (!file.isOpen())
        return "";

    MD5 md5;
    char buffer[1024];
    while (1)
    {
        qint64 length =  file.read(buffer, 1024);

        if (length > 0)
            md5.update(buffer, length);
        else
            break;
    }
    file.close();
    return md5.toString();
}

//上传文件：
void Widget::on_pushButton_clicked()
{
    //上传文件
    //文件名，文件大小，文件上传时间，MD5
    //怎么比较两个文件是否相同，根据内容生成唯一标识符
    // QString filePath=QFileDialog::getOpenFileName(this,tr("Qpenfile"),".","ALL files(*.*);;Images(*.png *.xpm *.jpg);;Text files(*.txt)");
    QString filePath = QFileDialog::getOpenFileName(this, tr("Open File"),
                                                    ".",//初始路径
                                                    "ALL files (*.*);;Images (*.png *.xpm *.jpg);;Text files (*.txt)"
                                                    );
    if(filePath.isEmpty())
        return;
    QString fileName=QFileInfo(filePath).fileName();
    qDebug()<<filePath<<fileName;

    //获取文件大小
    long long filesize;
    {
        QFile file(filePath);
        file.open(QIODevice::ReadOnly);
        filesize=file.size();
        file.close();
    }
    //上传时间
    QDateTime datetime=QDateTime::currentDateTime();
    QString strTime=datetime.toString("yyyy-MM-dd hh:mm:ss");

    //文件唯一标识符-MD5算法
    string strMd5=FileDigest(filePath);
    qDebug()<<filesize<<strMd5.c_str();

    //创建上传文件请求包
    STRU_UPLOADFILEINFORQ su;
    std::memset(su.m_fileInfo.m_szFileName,0,sizeof(su.m_fileInfo.m_szFileName));
    const QByteArray fileNameUtf8=fileName.toUtf8();
    std::strncpy(su.m_fileInfo.m_szFileName,fileNameUtf8.constData(),MAXSIZE-1);
    std::memset(su.m_fileInfo.m_szFileUploadTime,0,sizeof(su.m_fileInfo.m_szFileUploadTime));
    const QByteArray uploadTimeUtf8=strTime.toUtf8();
    std::strncpy(su.m_fileInfo.m_szFileUploadTime,uploadTimeUtf8.constData(),MAXSIZE-1);
    su.m_fileInfo.m_filesize=filesize;
    std::memset(su.m_szFileMD5,0,sizeof(su.m_szFileMD5));
    std::strncpy(su.m_szFileMD5,strMd5.c_str(),MAXSIZE-1);
    su.UserId=m_UserId;

    //上传文件的信息包
    STRU_FILEINFO* p=new STRU_FILEINFO;
    p->m_filepos=0;
    p->m_fileid=0;
    p->m_filesize=filesize;
    std::memset(p->m_szFileMD5,0,sizeof(p->m_szFileMD5));
    std::strncpy(p->m_szFileMD5,strMd5.c_str(),MAXSIZE-1);
    std::memset(p->m_szFileUploadTime,0,sizeof(p->m_szFileUploadTime));
    std::strncpy(p->m_szFileUploadTime,uploadTimeUtf8.constData(),MAXSIZE-1);
    std::memset(p->m_szFileName,0,sizeof(p->m_szFileName));
    std::strncpy(p->m_szFileName,fileNameUtf8.constData(),MAXSIZE-1);
    std::memset(p->m_szFilePath,0,sizeof(p->m_szFilePath));
    const QByteArray filePathUtf8=filePath.toUtf8();
    std::strncpy(p->m_szFilePath,filePathUtf8.constData(),sizeof(p->m_szFilePath)-1);

    m_fileInformation.push_back(p);






    m_pKernel->sendData((const char*)&su,sizeof(su));


}

void Widget::on_pushButton_2_clicked()
{
    if(m_UserId<=0)
        return;
    bool ok=false;
    const QString kw=QInputDialog::getText(this,QStringLiteral("搜索文件"),
                                             QStringLiteral("文件名关键词（留空则显示全部）："),QLineEdit::Normal,QString(),&ok);
    if(!ok)
        return;
    STRU_SEARCHFILERQ rq;
    rq.m_userId=m_UserId;
    std::memset(rq.m_szKeyword,0,sizeof(rq.m_szKeyword));
    const QByteArray utf=kw.toUtf8();
    std::strncpy(rq.m_szKeyword,utf.constData(),MAXSIZE-1);
    m_pKernel->sendData(reinterpret_cast<const char*>(&rq),sizeof(rq));
}

void Widget::on_pushButton_3_clicked()
{
    if(m_UserId<=0)
        return;
    const QString fn=currentSelectedFileName();
    if(fn.isEmpty()){
        QMessageBox::warning(this,QStringLiteral("删除"),QStringLiteral("请先在表格中选择要删除的文件。"));
        return;
    }
    if(QMessageBox::question(this,QStringLiteral("删除确认"),
                             QStringLiteral("确定从网盘删除「%1」？\n（若文件仅您使用，将同时删除服务器上的实体文件）").arg(fn),
                             QMessageBox::Yes|QMessageBox::No)!=QMessageBox::Yes)
        return;
    STRU_DELETEFILERQ rq;
    rq.m_userId=m_UserId;
    std::memset(rq.m_szFileName,0,sizeof(rq.m_szFileName));
    const QByteArray utf=fn.toUtf8();
    std::strncpy(rq.m_szFileName,utf.constData(),MAXSIZE-1);
    m_pKernel->sendData(reinterpret_cast<const char*>(&rq),sizeof(rq));
}

void Widget::on_pushButton_4_clicked()
{
    if(m_UserId<=0)
        return;
    if(m_downloadActive){
        QMessageBox::information(this,QStringLiteral("下载"),QStringLiteral("已有下载任务进行中，请稍候。"));
        return;
    }
    const QString fn=currentSelectedFileName();
    if(fn.isEmpty()){
        QMessageBox::warning(this,QStringLiteral("下载"),QStringLiteral("请先在表格中选择要下载的文件。"));
        return;
    }
    STRU_DOWNLOADFILEINFORQ rq;
    rq.UserId=m_UserId;
    std::memset(rq.m_szFileName,0,sizeof(rq.m_szFileName));
    const QByteArray utf=fn.toUtf8();
    std::strncpy(rq.m_szFileName,utf.constData(),MAXSIZE-1);
    m_pKernel->sendData(reinterpret_cast<const char*>(&rq),sizeof(rq));
}

void Widget::slots_deletefilers(STRU_DELETEFILERS *psr)
{
    if(psr->m_szResult==_deletefile_success){
        QMessageBox::information(this,QStringLiteral("删除"),QStringLiteral("删除成功。"));
        requestRefreshFileList();
    }else{
        QMessageBox::warning(this,QStringLiteral("删除"),QStringLiteral("删除失败，请确认该文件仍在列表中。"));
    }
}

void Widget::slots_downloadfileinfors(STRU_DOWNLOADFILEINFORS *psr)
{
    if(psr->m_szResult!=_downloadfile_ok){
        const QString msg=(psr->m_szResult==_downloadfile_notfound)
            ? QStringLiteral("服务器上未找到该文件。")
            : QStringLiteral("无法开始下载。");
        QMessageBox::warning(this,QStringLiteral("下载"),msg);
        return;
    }
    const QString defaultName=QString::fromUtf8(psr->m_szFileName);
    const QString savePath=QFileDialog::getSaveFileName(this,QStringLiteral("保存文件到"),defaultName);
    if(savePath.isEmpty())
        return;
    m_downloadFile=std::make_unique<QFile>(savePath);
    if(!m_downloadFile->open(QIODevice::WriteOnly)){
        QMessageBox::warning(this,QStringLiteral("下载"),QStringLiteral("无法创建本地文件。"));
        m_downloadFile.reset();
        return;
    }
    m_downloadWritten=0;
    m_downloadTotal=psr->m_fileSize;
    m_downloadFileId=psr->m_fileID;
    m_downloadActive=true;
    STRU_DOWNLOADFILEBLOCKRQ brq;
    brq.UserId=m_UserId;
    brq.m_fileID=m_downloadFileId;
    brq.m_pos=0;
    m_pKernel->sendData(reinterpret_cast<const char*>(&brq),sizeof(brq));
}

void Widget::slots_downloadfileblockrs(STRU_DOWNLOADFILEBLOCKRS *psr)
{
    if(!m_downloadActive||!m_downloadFile)
        return;
    if(psr->m_fileID!=m_downloadFileId)
        return;
    if(psr->m_filebocksize>0){
        const qint64 w=m_downloadFile->write(psr->m_szFileContent,psr->m_filebocksize);
        if(w!=psr->m_filebocksize){
            QMessageBox::warning(this,QStringLiteral("下载"),QStringLiteral("写入磁盘失败，下载已中止。"));
            m_downloadFile->close();
            m_downloadFile.reset();
            m_downloadActive=false;
            return;
        }
        m_downloadWritten+=psr->m_filebocksize;
    }
    if(psr->m_isLast){
        m_downloadFile->close();
        m_downloadFile.reset();
        m_downloadActive=false;
        if(m_downloadWritten<m_downloadTotal){
            QMessageBox::warning(this,QStringLiteral("下载"),QStringLiteral("下载不完整，请重试。"));
        }else{
            QMessageBox::information(this,QStringLiteral("下载"),QStringLiteral("下载完成。"));
        }
        return;
    }
    STRU_DOWNLOADFILEBLOCKRQ brq;
    brq.UserId=m_UserId;
    brq.m_fileID=m_downloadFileId;
    brq.m_pos=m_downloadWritten;
    m_pKernel->sendData(reinterpret_cast<const char*>(&brq),sizeof(brq));
}

void Widget::slots_sharefilers(STRU_SHAREFILERS *psr)
{
    if(psr->m_szResult!=_sharefile_success){
        const QString msg=(psr->m_szResult==_sharefile_notfound)
            ? QStringLiteral("分享失败：未找到该文件。")
            : QStringLiteral("分享失败，请稍后重试。");
        QMessageBox::warning(this,QStringLiteral("分享"),msg);
        return;
    }
    const QString code=QString::fromUtf8(psr->m_szShareCode);
    if(QClipboard *cb=QApplication::clipboard())
        cb->setText(code);
    QMessageBox::information(this,QStringLiteral("分享"),
                             QStringLiteral("分享码：%1\n已复制到剪贴板。").arg(code));
}

void Widget::slots_getfilers(STRU_GETFILERS *psr)
{
    switch(psr->m_szResult){
    case _getfile_success:
        QMessageBox::information(this,QStringLiteral("提取"),
                                 QStringLiteral("提取成功：%1").arg(QString::fromUtf8(psr->m_szFileName)));
        requestRefreshFileList();
        break;
    case _getfile_already_owned:
        QMessageBox::information(this,QStringLiteral("提取"),
                                 QStringLiteral("该文件已在你的网盘中。"));
        requestRefreshFileList();
        break;
    case _getfile_code_invalid:
        QMessageBox::warning(this,QStringLiteral("提取"),
                             QStringLiteral("分享码无效。"));
        break;
    default:
        QMessageBox::warning(this,QStringLiteral("提取"),
                             QStringLiteral("提取失败，请稍后重试。"));
        break;
    }
}

void Widget::on_pushButton_5_clicked()
{
    if(m_UserId<=0)
        return;
    const QString fn=currentSelectedFileName();
    if(fn.isEmpty()){
        QMessageBox::warning(this,QStringLiteral("分享"),QStringLiteral("请先在表格中选择要分享的文件。"));
        return;
    }
    STRU_SHAREFILERQ rq;
    rq.m_userId=m_UserId;
    std::memset(rq.m_szFileName,0,sizeof(rq.m_szFileName));
    const QByteArray utf=fn.toUtf8();
    std::strncpy(rq.m_szFileName,utf.constData(),MAXSIZE-1);
    m_pKernel->sendData(reinterpret_cast<const char*>(&rq),sizeof(rq));
}

void Widget::on_pushButton_6_clicked()
{
    if(m_UserId<=0)
        return;
    bool ok=false;
    const QString code=QInputDialog::getText(this,QStringLiteral("提取文件"),
                                             QStringLiteral("请输入分享码："),
                                             QLineEdit::Normal,QString(),&ok).trimmed();
    if(!ok||code.isEmpty())
        return;
    STRU_GETFILERQ rq;
    rq.m_userId=m_UserId;
    std::memset(rq.m_szShareCode,0,sizeof(rq.m_szShareCode));
    const QByteArray utf=code.toUtf8();
    std::strncpy(rq.m_szShareCode,utf.constData(),MAXSIZE-1);
    m_pKernel->sendData(reinterpret_cast<const char*>(&rq),sizeof(rq));
}

