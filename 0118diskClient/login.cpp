#include "login.h"
#include "ui_login.h"
#include <QFont>
#include <QFontDatabase>
#include <QIcon>
#include <QLineEdit>
#include <QList>
#include <QMessageBox>
#include <cstring>

namespace {
// 与源文件编码无关：UTF-8 字节序列，经 QString::fromUtf8 转为 QString
static const char kPhTel[] =
    "\xe8\xaf\xb7\xe8\xbe\x93\xe5\x85\xa5\xe7\x94\xb5\xe8\xaf\x9d\xe5\x8f\xb7\xe7\xa0\x81";
static const char kPhUser[] =
    "\xe8\xaf\xb7\xe8\xbe\x93\xe5\x85\xa5\xe7\x94\xa8\xe6\x88\xb7\xe5\x90\x8d";
static const char kPhPwd[] =
    "\xe8\xaf\xb7\xe8\xbe\x93\xe5\x85\xa5\xe5\xaf\x86\xe7\xa0\x81";
static const char kReg[] = "\xe6\xb3\xa8\xe5\x86\x8c";
static const char kLog[] = "\xe7\x99\xbb\xe5\xbd\x95";
static const char kTitle[] = "\xe4\xba\x91\xe7\x9b\x98\xe7\x99\xbb\xe5\xbd\x95";
static const char kRegOk[] =
    "\xe6\xb3\xa8\xe5\x86\x8c\xe6\x88\x90\xe5\x8a\x9f\xef\xbc\x8c\xe8\xaf\xb7\xe5\x88\x87\xe6\x8d\xa2\xe5\x88\xb0\xe3\x80\x8c\xe7\x99\xbb\xe5\xbd\x95\xe3\x80\x8d\xe9\xa1\xb5\xe7\xad\xbe\xe7\x99\xbb\xe5\xbd\x95\xe3\x80\x82";
static const char kRegFail[] =
    "\xe6\xb3\xa8\xe5\x86\x8c\xe5\xa4\xb1\xe8\xb4\xa5\xef\xbc\x8c\xe8\xaf\xb7\xe6\xa3\x80\xe6\x9f\xa5\xe4\xbf\xa1\xe6\x81\xaf\xe6\x98\xaf\xe5\x90\xa6\xe5\xb7\xb2\xe8\xa2\xab\xe5\x8d\xa0\xe7\x94\xa8\xe6\x88\x96\xe7\xa8\x8d\xe5\x90\x8e\xe9\x87\x8d\xe8\xaf\x95\xe3\x80\x82";

static QString U(const char *utf8)
{
    return QString::fromUtf8(utf8);
}

static QFont cjkUiFont()
{
    const QStringList prefers{
        QStringLiteral("Microsoft YaHei UI"),
        QStringLiteral("Microsoft YaHei"),
        QStringLiteral("SimHei"),
        QStringLiteral("SimSun"),
    };
    QFontDatabase fd;
    for (const QString &fam : prefers) {
        if (fd.hasFamily(fam))
            return QFont(fam, 10);
    }
    return QFont(QStringLiteral("Microsoft YaHei UI"), 10);
}
} // namespace

Login::Login(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Login)
{
    ui->setupUi(this);

    const QFont f = cjkUiFont();
    setFont(f);

    setWindowTitle(U(kTitle));
    setWindowIcon(QIcon(":/diskdirve.jpg"));

    ui->lineEdit_rTel->setPlaceholderText(U(kPhTel));
    ui->lineEdit_rUserName->setPlaceholderText(U(kPhUser));
    ui->lineEdit_rPassword->setPlaceholderText(U(kPhPwd));
    ui->pushButton->setText(U(kReg));

    ui->lineEdit_lTel->setPlaceholderText(U(kPhTel));
    ui->lineEdit_lUserName->setPlaceholderText(U(kPhUser));
    ui->lineEdit_lPassWord->setPlaceholderText(U(kPhPwd));
    ui->pushButton_2->setText(U(kLog));

    const QList<QLineEdit *> edits{ui->lineEdit_rTel,  ui->lineEdit_rUserName, ui->lineEdit_rPassword,
                                   ui->lineEdit_lTel, ui->lineEdit_lUserName, ui->lineEdit_lPassWord};
    for (QLineEdit *e : edits)
        e->setFont(f);
    ui->pushButton->setFont(f);
    ui->pushButton_2->setFont(f);
    ui->tabWidget->setFont(f);
}

Login::~Login()
{
    delete ui;
}

//注册
void Login::on_pushButton_clicked()
{
    QString strTel=ui->lineEdit_rTel->text().trimmed();
    QString strUserName=ui->lineEdit_rUserName->text().trimmed();
    QString strPassword=ui->lineEdit_rPassword->text();

    const QByteArray userUtf8=strUserName.toUtf8();
    const QByteArray pwdUtf8=strPassword.toUtf8();
    STRU_REGISTERRQ sr;
    sr.m_tel=strTel.toLongLong();
    std::memset(sr.m_szName,0,sizeof(sr.m_szName));
    std::memset(sr.m_szPassword,0,sizeof(sr.m_szPassword));
    std::strncpy(sr.m_szName,userUtf8.constData(),MAXSIZE-1);
    std::strncpy(sr.m_szPassword,pwdUtf8.constData(),MAXSIZE-1);

    m_pIkernel->sendData((const char*)&sr,sizeof(sr));

}

//登录
void Login::on_pushButton_2_clicked()
{
    QString strTel=ui->lineEdit_lTel->text().trimmed();
    QString strUserName=ui->lineEdit_lUserName->text().trimmed();
    QString strPassword=ui->lineEdit_lPassWord->text();

    const QByteArray userUtf8=strUserName.toUtf8();
    const QByteArray pwdUtf8=strPassword.toUtf8();
    STRU_LOGINRQ sl;
    sl.m_tel=strTel.toLongLong();
    std::memset(sl.m_szName,0,sizeof(sl.m_szName));
    std::memset(sl.m_szPassword,0,sizeof(sl.m_szPassword));
    std::strncpy(sl.m_szName,userUtf8.constData(),MAXSIZE-1);
    std::strncpy(sl.m_szPassword,pwdUtf8.constData(),MAXSIZE-1);

    m_pIkernel->sendData((const char*)&sl,sizeof(sl));

    return;
}

void Login::slot_registers(STRU_REGISTERRS *psr)
{
    if(psr->m_szResult==_register_success)
        QMessageBox::information(this,U(kReg),U(kRegOk));
    else
        QMessageBox::warning(this,U(kReg),U(kRegFail));
}
