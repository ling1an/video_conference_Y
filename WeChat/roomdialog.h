#ifndef ROOMDIALOG_H
#define ROOMDIALOG_H

#include <QDialog>
#include<QVBoxLayout>
#include"usershow.h"
#include<QMessageBox>
namespace Ui {
class RoomDialog;
}

class RoomDialog : public QDialog
{
    Q_OBJECT
signals:
    void SIG_close();

    void SIG_AudioStart();

    void SIG_AudioPause();

    void SIG_VideoStart();

    void SIG_VideoPause();

    void SIG_ScreenStart();

    void SIG_ScreenPause();

public:
    explicit RoomDialog(QWidget *parent = nullptr);
    ~RoomDialog();
    std::map<int,UserShow*> m_mapIDToUserShow;

public slots:
    void slot_setInfo(QString roomid);

    void slot_addUserShow(UserShow*user);

    void slot_refreshUser(int id, QImage & img);

    void slot_removeUserShow(UserShow*user);

    void slot_removeUserShow(int id);

    void slot_setAudioCheck(bool check);

    void slot_setVideoCheck(bool check);

    void slot_setScreenCheck(bool check);

    void slot_clearUserShow();

    void slot_setBigEmgId(int id, QString name);

private slots:
    void on_pb_close_clicked();

    void on_pb_quit_clicked();

    void closeEvent(QCloseEvent *event);

    void on_cb_audio_clicked();

    void on_cb_video_clicked();

    void on_cb_desk_clicked();

private:
    Ui::RoomDialog *ui;
    QVBoxLayout* m_mainLayout;


};

#endif // ROOMDIALOG_H
