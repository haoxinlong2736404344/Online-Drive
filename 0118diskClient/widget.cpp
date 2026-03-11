#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    m_pKernel=new TCPkernel;
    m_plogin=new Login;
    m_plogin->getIKernel(m_pKernel);
    m_UserId=0;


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


}

Widget::~Widget()
{
    delete ui;
    delete m_pKernel;
    delete m_plogin;
}

//登录槽函数
void Widget::slots_loginrs(STRU_LOGINRS *pzrs)
{
    const char* pzresult="_login_usernoexists";

    if(pzrs->m_szResult ==_login_user_password_err)
    {
        pzresult="密码输入错误";
        //重新输入密码

    }
    else if(pzrs->m_szResult==_login_user_success)
    {
        pzresult="登录成功";
        m_plogin->hide();
        this->show();
        m_UserId=pzrs->m_userId;
        STRU_GETFILELISTRQ sq;
        sq.m_userId=m_UserId;
        m_pKernel->sendData((const char*)&sq,sizeof(sq));   //发送数据
        return;
    }
    QMessageBox::information(this,"登录",pzresult);
}

//获取文件列表
void Widget::slots_getfilelistrs(STRU_GETFILELISTRS *pzrs)
{
    QTableWidgetItem* pItem;
    QString str;
    m_FileNum=pzrs->m_nFileNum;
    for(int i=0;i<pzrs->m_nFileNum;i++)
    {
        pItem=new QTableWidgetItem(QIcon(":/file.jpg"),pzrs->m_aryFileInfo[i].m_szFileName);
        ui->tableWidget->setItem(i,0,pItem);
        str=QString::number(pzrs->m_aryFileInfo[i].m_filesize);
        pItem=new QTableWidgetItem(str);
        ui->tableWidget->setItem(i,1,pItem);

        pItem=new QTableWidgetItem(pzrs->m_aryFileInfo[i].m_szFileUploadTime);
        ui->tableWidget->setItem(i,2,pItem);
    }
}

//上传文件槽函数
void Widget::slot_uploadfileinfors(STRU_UPLOADFILEINFORS *psu)
{
    STRU_FILEINFO* p=NULL;
    auto ite=m_fileInformation.begin();
    while(ite!=m_fileInformation.end())
    {
        if(0==strcmp(psu->m_szFileMD5,(*ite)->m_szFileMD5)&&0==strcmp(psu->m_szFileName,(*ite)->m_szFileName))
        {
            p=*ite;
            m_fileInformation.erase(ite);
            break;
        }
        ++ite;
    }
    switch (psu->m_szResult) {
    case _uploadfile_isuploaded:
        QMessageBox::information(this,"file_upload","file_is_uploaded");
        break;
    case _uploadfile_flash:     //将文件信息显示到控件上

        break;
    case _uploadfile_continue:
    case _uploadfile_normal:
        //正常传输文件
        {
            STRU_UPLOADFILEBLOCKRQ su;
            su.UserId=m_UserId;
            su.m_fileID=psu->m_fileID;
            FILE* pfile=fopen(p->m_szFilePath,"rb");
            //判断是否时断点续传
            if(psu->m_pos>0)
            {
                fseek(pfile,psu->m_pos,SEEK_SET);
            }
            while(1)
            {
                int nreadnum=fread(su.m_szFileContent,sizeof(char),sizeof(su.m_szFileContent),pfile);
                if(nreadnum>0)
                {
                    su.m_filebocksize=nreadnum;
                    m_pKernel->sendData((const char*)&su,sizeof(su));
                }
                else
                    break;
            }

        }
        break;
    default:
        break;
    }

    QTableWidgetItem* pItem;
    QString str;
    pItem=new QTableWidgetItem(QIcon(":/file.jpg"),psu->m_szFileName);
    ui->tableWidget->setItem(m_FileNum,0,pItem);
    str=QString::number((*ite)->m_filesize);
    pItem=new QTableWidgetItem(str);
    ui->tableWidget->setItem(m_FileNum,1,pItem);

    pItem=new QTableWidgetItem((*ite)->m_szFileUploadTime);
    ui->tableWidget->setItem(m_FileNum,2,pItem);
    ++m_FileNum;
    m_fileInformation.erase(ite);
    QMessageBox::information(this,"文件","文件上传成功");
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
    QString fileName=filePath.section('/',-1);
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
    std::strcpy(su.m_fileInfo.m_szFileName,fileName.toStdString().c_str());
    std::strcpy(su.m_fileInfo.m_szFileUploadTime,strTime.toStdString().c_str());
    su.m_fileInfo.m_filesize=filesize;
    std::strcpy(su.m_szFileMD5,strMd5.c_str());
    su.UserId=m_UserId;

    //上传文件的信息包
    STRU_FILEINFO* p=new STRU_FILEINFO;
    p->m_filepos=0;
    p->m_fileid=0;
    p->m_filesize=filesize;
    std::strcpy(p->m_szFileMD5,strMd5.c_str());
    std::strcpy(p->m_szFileUploadTime,strTime.toStdString().c_str());
    std::strcpy(p->m_szFileName,fileName.toStdString().c_str());
    std::strcpy(p->m_szFilePath,filePath.toStdString().c_str());

    m_fileInformation.push_back(p);






    m_pKernel->sendData((const char*)&su,sizeof(su));


}

