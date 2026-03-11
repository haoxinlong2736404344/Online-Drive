#ifndef LOGIN_H
#define LOGIN_H

#include <QWidget>
#include"Kernel/IKernel.h"
#include"Pakef.h"
#include<QMessageBox>

namespace Ui {
class Login;
}

class Login : public QWidget
{
    Q_OBJECT

public:
    explicit Login(QWidget *parent = nullptr);
    ~Login();

public:
    void getIKernel(IKernel* pkernel)
    {
        m_pIkernel=pkernel;
    }

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

public slots:
    void slot_registers(STRU_REGISTERRS*);

private:
    Ui::Login *ui;
    IKernel* m_pIkernel;
};

#endif // LOGIN_H
