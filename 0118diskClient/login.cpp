#include "login.h"
#include "ui_login.h"
#include<QIcon>

Login::Login(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Login)
{
    ui->setupUi(this);
    setWindowTitle("disk");
    setWindowIcon(QIcon(":/diskdirve.jpg"));

}

Login::~Login()
{
    delete ui;
}

//注册
void Login::on_pushButton_clicked()
{
    QString strTel=ui->lineEdit_rTel->text();
    QString strUserName=ui->lineEdit_rUserName->text();
    QString strPassword=ui->lineEdit_rPassword->text();

    STRU_REGISTERRQ sr;
    sr.m_tel=strTel.toLongLong();
    std::strcpy(sr.m_szName,strUserName.toStdString().c_str());
    std::strcpy(sr.m_szPassword,strPassword.toStdString().c_str());

    m_pIkernel->sendData((const char*)&sr,sizeof(sr));

}

//登录
void Login::on_pushButton_2_clicked()
{
    QString strTel=ui->lineEdit_lTel->text();
    QString strUserName=ui->lineEdit_lUserName->text();
    QString strPassword=ui->lineEdit_lPassWord->text();

    STRU_LOGINRQ sl;
    sl.m_tel=strTel.toLongLong();
    std::strcpy(sl.m_szName,strUserName.toStdString().c_str());
    std::strcpy(sl.m_szPassword,strPassword.toStdString().c_str());

    m_pIkernel->sendData((const char*)&sl,sizeof(sl));

    return;
}

void Login::slot_registers(STRU_REGISTERRS *psr)
{
    const char* str="_register_err";
    if(psr->m_szResult==_register_success)
    {
        str="_register_success";
    }
    QMessageBox::information(this,"OK",str);
}

