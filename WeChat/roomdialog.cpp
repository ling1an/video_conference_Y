#include "roomdialog.h"
#include "ui_roomdialog.h"

RoomDialog::RoomDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::RoomDialog)
{
    ui->setupUi(this);

    m_mainLayout=new QVBoxLayout;

    m_mainLayout->setContentsMargins(0,0,0,0);
    m_mainLayout->setSpacing(5);


    //设置一个竖直布局的画布，可以向和这个里面添加空间
    ui->wdg_list->setLayout(m_mainLayout);

//    for(int i=0;i<6;i++){

//        UserShow* user1=new UserShow;
//        user1->slot_setInfo(i+1,QString("测试%1").arg(i+1));
 //       slot_addUserShow(user1);
//    }

}

RoomDialog::~RoomDialog()
{
    delete ui;
}

void RoomDialog::slot_setInfo(QString roomid)
{
    QString title=QString("房间号：%1").arg(roomid);
    setWindowTitle(title);
    ui->lb_title->setText(title);
}

void RoomDialog::slot_addUserShow(UserShow *user)
{
    m_mainLayout->addWidget(user);
    m_mapIDToUserShow[user->m_id]=user;

}

void RoomDialog::slot_refreshUser(int id, QImage &img)
{

    if(ui->wdg_userShow->m_id==id){

        ui->wdg_userShow->slot_setImage(img);
    }
    if(m_mapIDToUserShow.count(id)>0){
        UserShow*user=m_mapIDToUserShow[id];
        user->slot_setImage(img);
    }
    //ui->wdg_userShow->paintBlack();
}

void RoomDialog::slot_removeUserShow(UserShow *user)
{
    user->hide();
    m_mainLayout->removeWidget(user);
}

void RoomDialog::slot_removeUserShow(int id)
{
    // 1. 检查用户ID是否存在于std::map中
    // std::map用find()判断键是否存在，返回end()表示不存在
    auto it = m_mapIDToUserShow.find(id);
    if (it == m_mapIDToUserShow.end()) {
        return; // 不存在该用户，直接返回
    }

    // 2. 取出UserShow对象，调用UI移除逻辑
    UserShow* user = it->second; // it是迭代器，first是键（id），second是值（UserShow*）
    slot_removeUserShow(user);

    // 3. 关键：从std::map中删除该键值对（避免残留）
    m_mapIDToUserShow.erase(it); // 传入迭代器删除，效率更高（无需二次查找）
    // 也可以直接传id：m_mapIDToUserShow.erase(id);

    //m_mapIDToUserShow.erase(it);
}

void RoomDialog::slot_setAudioCheck(bool check)
{
    ui->cb_audio->setCheckable(check);
}

void RoomDialog::slot_setScreenCheck(bool check)
{
    ui->cb_desk->setCheckable(check);
}

void RoomDialog::slot_setVideoCheck(bool check)
{
    ui->cb_video->setCheckable(check);
    ui->cb_video->setEnabled(true);
}


void RoomDialog::slot_clearUserShow()
{
    // 遍历map，彻底清理控件和数据（修复前仅移除控件，未清空map）
    auto it = m_mapIDToUserShow.begin();
    while (it != m_mapIDToUserShow.end()) {
        UserShow* user = it->second;
        // 1. 从布局中移除
        m_mainLayout->removeWidget(user);
        // 2. 隐藏控件（避免视觉残留）
        user->hide();
        // 3. 销毁控件（释放内存）
        delete user;
        // 4. 从map中删除条目（关键：避免残留ID）
        it = m_mapIDToUserShow.erase(it); // 用迭代器删除，避免迭代失效
    }
}

void RoomDialog::slot_setBigEmgId(int id,QString name)
{

    QImage emptyImg;
    ui->wdg_userShow->slot_setImage(emptyImg);
    ui->wdg_userShow->slot_setInfo(id,name);
}
//退出房间
void RoomDialog::on_pb_close_clicked()
{
    this->close();
}

//退出房间
void RoomDialog::on_pb_quit_clicked()
{
    this->close();
}
//关闭时间
void RoomDialog::closeEvent(QCloseEvent *event)
{
    if(QMessageBox::question(this,"退出提示","是否退出会议")==QMessageBox::Yes){
        //发送退出房间信号

        Q_EMIT SIG_close();

        event->accept();
        return;
    }
    event->ignore();
}



//开启、关闭音频
void RoomDialog::on_cb_audio_clicked()
{
    if(ui->cb_audio->isChecked()){
        //ui->cb_audio->setChecked(false);
        Q_EMIT SIG_AudioStart();

    }else{

        //ui->cb_audio->setChecked(true);
        Q_EMIT SIG_AudioPause();

    }
}


void RoomDialog::on_cb_video_clicked()
{
    if(ui->cb_video->isChecked()){
        ui->cb_desk->setEnabled(false);
        Q_EMIT SIG_ScreenPause();
        Q_EMIT SIG_VideoStart();
        //ui->cb_audio->setChecked(false);
    }else{

        Q_EMIT SIG_VideoPause();
        ui->cb_desk->setEnabled(true);
        //ui->cb_video->setChecked(true);
    }
}


void RoomDialog::on_cb_desk_clicked()
{
    if(ui->cb_desk->isChecked()){
        ui->cb_video->setEnabled(false);
        Q_EMIT SIG_VideoPause();
        Q_EMIT SIG_ScreenStart();

        //ui->cb_audio->setChecked(false);
    }else{
        Q_EMIT SIG_ScreenPause();
        ui->cb_video->setEnabled(true);
        //ui->cb_video->setChecked(true);
    }
}

