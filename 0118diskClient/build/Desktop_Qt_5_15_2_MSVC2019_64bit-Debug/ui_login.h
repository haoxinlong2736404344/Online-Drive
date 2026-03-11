/********************************************************************************
** Form generated from reading UI file 'login.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGIN_H
#define UI_LOGIN_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Login
{
public:
    QTabWidget *tabWidget;
    QWidget *tab;
    QLabel *label;
    QLineEdit *lineEdit_rTel;
    QLabel *label_2;
    QLineEdit *lineEdit_rUserName;
    QLabel *label_3;
    QLineEdit *lineEdit_rPassword;
    QPushButton *pushButton;
    QWidget *tab_2;
    QLineEdit *lineEdit_lTel;
    QLabel *label_4;
    QLineEdit *lineEdit_lUserName;
    QLabel *label_5;
    QLineEdit *lineEdit_lPassWord;
    QLabel *label_6;
    QPushButton *pushButton_2;

    void setupUi(QWidget *Login)
    {
        if (Login->objectName().isEmpty())
            Login->setObjectName(QString::fromUtf8("Login"));
        Login->resize(490, 400);
        tabWidget = new QTabWidget(Login);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setGeometry(QRect(50, 30, 351, 301));
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        label = new QLabel(tab);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(10, 10, 41, 21));
        lineEdit_rTel = new QLineEdit(tab);
        lineEdit_rTel->setObjectName(QString::fromUtf8("lineEdit_rTel"));
        lineEdit_rTel->setGeometry(QRect(110, 10, 151, 21));
        label_2 = new QLabel(tab);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(10, 40, 71, 21));
        lineEdit_rUserName = new QLineEdit(tab);
        lineEdit_rUserName->setObjectName(QString::fromUtf8("lineEdit_rUserName"));
        lineEdit_rUserName->setGeometry(QRect(110, 40, 151, 21));
        label_3 = new QLabel(tab);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(10, 70, 71, 21));
        lineEdit_rPassword = new QLineEdit(tab);
        lineEdit_rPassword->setObjectName(QString::fromUtf8("lineEdit_rPassword"));
        lineEdit_rPassword->setGeometry(QRect(110, 70, 151, 21));
        lineEdit_rPassword->setEchoMode(QLineEdit::EchoMode::Password);
        pushButton = new QPushButton(tab);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(80, 140, 81, 31));
        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName(QString::fromUtf8("tab_2"));
        lineEdit_lTel = new QLineEdit(tab_2);
        lineEdit_lTel->setObjectName(QString::fromUtf8("lineEdit_lTel"));
        lineEdit_lTel->setGeometry(QRect(120, 30, 151, 21));
        label_4 = new QLabel(tab_2);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setGeometry(QRect(20, 60, 71, 21));
        lineEdit_lUserName = new QLineEdit(tab_2);
        lineEdit_lUserName->setObjectName(QString::fromUtf8("lineEdit_lUserName"));
        lineEdit_lUserName->setGeometry(QRect(120, 60, 151, 21));
        label_5 = new QLabel(tab_2);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(20, 90, 71, 21));
        lineEdit_lPassWord = new QLineEdit(tab_2);
        lineEdit_lPassWord->setObjectName(QString::fromUtf8("lineEdit_lPassWord"));
        lineEdit_lPassWord->setGeometry(QRect(120, 90, 151, 21));
        lineEdit_lPassWord->setEchoMode(QLineEdit::EchoMode::Password);
        label_6 = new QLabel(tab_2);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setGeometry(QRect(20, 30, 41, 21));
        pushButton_2 = new QPushButton(tab_2);
        pushButton_2->setObjectName(QString::fromUtf8("pushButton_2"));
        pushButton_2->setGeometry(QRect(99, 157, 91, 21));
        tabWidget->addTab(tab_2, QString());

        retranslateUi(Login);

        tabWidget->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(Login);
    } // setupUi

    void retranslateUi(QWidget *Login)
    {
        Login->setWindowTitle(QCoreApplication::translate("Login", "Form", nullptr));
        label->setText(QCoreApplication::translate("Login", "Tel", nullptr));
        lineEdit_rTel->setPlaceholderText(QCoreApplication::translate("Login", "\350\257\267\350\276\223\345\205\245\347\224\265\350\257\235\345\217\267\347\240\201", nullptr));
        label_2->setText(QCoreApplication::translate("Login", "UserName", nullptr));
        lineEdit_rUserName->setPlaceholderText(QCoreApplication::translate("Login", "\350\257\267\350\276\223\345\205\245\347\224\250\346\210\267\345\220\215\357\274\232", nullptr));
        label_3->setText(QCoreApplication::translate("Login", "PassWord", nullptr));
        lineEdit_rPassword->setPlaceholderText(QCoreApplication::translate("Login", "\350\257\267\350\276\223\345\205\245\345\257\206\347\240\201\357\274\232", nullptr));
        pushButton->setText(QCoreApplication::translate("Login", "\346\263\250\345\206\214", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("Login", "\346\263\250\345\206\214", nullptr));
        lineEdit_lTel->setPlaceholderText(QCoreApplication::translate("Login", "\350\257\267\350\276\223\345\205\245\347\224\265\350\257\235\345\217\267\347\240\201\357\274\232", nullptr));
        label_4->setText(QCoreApplication::translate("Login", "UserName", nullptr));
        lineEdit_lUserName->setPlaceholderText(QCoreApplication::translate("Login", "\350\257\267\350\276\223\345\205\245\347\224\250\346\210\267\345\220\215\357\274\232", nullptr));
        label_5->setText(QCoreApplication::translate("Login", "PassWord", nullptr));
        lineEdit_lPassWord->setPlaceholderText(QCoreApplication::translate("Login", "\350\257\267\350\276\223\345\205\245\345\257\206\347\240\201\357\274\232", nullptr));
        label_6->setText(QCoreApplication::translate("Login", "Tel", nullptr));
        pushButton_2->setText(QCoreApplication::translate("Login", "\347\231\273\345\275\225", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QCoreApplication::translate("Login", "\347\231\273\345\275\225", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Login: public Ui_Login {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGIN_H
