#include "dialog.h"
#include "ui_dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);

    m_pAudioRead=new Audio_Read;
    m_pAudioWrite =new Audio_Write;

    connect(m_pAudioRead, &Audio_Read::SIG_audioFrame,
            m_pAudioWrite, &Audio_Write::slot_net_rx);

    m_pVideoRead=new VideoRead;
    connect(m_pVideoRead,SIGNAL(SIG_sendVideoFrame(QImage)),this,SLOT(slot_sendVideoFrame(QImage)));

    m_pScreenRead=new ScreenRead;
    connect(m_pScreenRead,SIGNAL(SIG_getScreenFrame(QImage)),this,SLOT(slot_sendScreenFrame(QImage)));
}

Dialog::~Dialog()
{
    delete ui;
}



void Dialog::on_pb_start_clicked()
{
    m_pAudioRead->start();
}


void Dialog::on_pb_pause_clicked()
{
    m_pAudioRead->pause();
}



void Dialog::on_pb_start_video_clicked()
{
    m_pVideoRead->slot_openVideo();
}


void Dialog::on_pb_pause_2_clicked()
{
    m_pVideoRead->slot_closeVideo();
}

void Dialog::slot_sendVideoFrame(QImage img)
{
    QPixmap pix=QPixmap::fromImage(img);

    ui->lb_videoshow->setPixmap(pix);
    //更新

    ui->lb_videoshow->update();
}

void Dialog::slot_sendScreenFrame(QImage img)
{
    QPixmap pix=QPixmap::fromImage(img);

    ui->lb_videoshow->setPixmap(pix);
    //更新

    ui->lb_videoshow->update();
}


void Dialog::on_pb_start_screen_clicked()
{
    m_pScreenRead->slot_openVideo();
}


void Dialog::on_pb_pause_video_2_clicked()
{
    m_pScreenRead->slot_closeVideo();
}

