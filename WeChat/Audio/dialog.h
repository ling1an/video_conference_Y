#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include "audio_read.h"
#include "audio_write.h"
#include "videoread.h"
#include"screenread.h"
QT_BEGIN_NAMESPACE
namespace Ui { class Dialog; }
QT_END_NAMESPACE

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();

private slots:
    void on_pb_start_clicked();

    void on_pb_pause_clicked();

    void on_pb_start_video_clicked();

    void on_pb_pause_2_clicked();

    void slot_sendVideoFrame(QImage img);

    void slot_sendScreenFrame(QImage img);



    void on_pb_start_screen_clicked();

    void on_pb_pause_video_2_clicked();

private:
    Ui::Dialog *ui;
    Audio_Read* m_pAudioRead;
    Audio_Write* m_pAudioWrite;
    VideoRead * m_pVideoRead;
    ScreenRead *m_pScreenRead;

};
#endif // DIALOG_H
