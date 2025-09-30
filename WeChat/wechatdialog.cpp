#include "wechatdialog.h"
#include "ui_wechatdialog.h"
#include<QMessageBox>

WeChatDialog::WeChatDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::WeChatDialog)
{
    ui->setupUi(this);

    setWindowTitle("龙哥会议模拟器");
}

WeChatDialog::~WeChatDialog()
{
    delete ui;
}

void WeChatDialog::closeEvent(QCloseEvent *event)
{
    qDebug()<<__func__;
    if(QMessageBox::question(this,"提示","是否退出？")==QMessageBox::Yes){
        Q_EMIT SIG_close();
        event->accept();
    }else{

        event->ignore();
    }
}

void WeChatDialog::setInfo(QString name, int icon)
{
    //设置名字和头像
    ui->lb_name->setText(name);
}

//创建房间的转到槽
void WeChatDialog::on_pb_create_clicked()
{
    Q_EMIT SIG_createRoom();
}

//加入房间的转到槽
void WeChatDialog::on_pb_join_clicked()
{
    Q_EMIT SIG_joinRoom();
}

