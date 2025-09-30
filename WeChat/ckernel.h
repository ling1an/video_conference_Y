#ifndef CKERNEL_H
#define CKERNEL_H

#include <QObject>
#include "wechatdialog.h"
#include "TcpClientMediator.h"
#include "packdef.h"
#include "logindialog.h"
#include <string>
#include <QSettings>
#include <QApplication>
#include <QFileInfo>
#include <md5.h>
#include <QString>
#include <QMessageBox>
#include <QInputDialog>
#include <QRegExp>
#include "roomdialog.h"
#include <QTime>
#include "audio_read.h"
#include "audio_write.h"
#include <QMutex>
#include"videoread.h"
#include"screenread.h"
#include"threadworker.h"


//协议映射表使用的类型
class Ckernel;
typedef void (Ckernel::*PFUN)(uint sock,char*buf,int nlen);

class SendVideoWorker;

class Ckernel : public QObject
{
    Q_OBJECT
public:
    explicit Ckernel(QObject *parent = nullptr);

    static Ckernel* GetInstance(){
        static Ckernel kernel;
        return & kernel;
    }


signals:
    void SIG_SendVideo(char* buf,int nlen);

public slots:
    //设置协议映射关系
    void setNetPackMap();
    //初始化配置
    void initConfig();

    //回收
    void slot_destroy();


    //发送登录信息
    void slot_loginCommit(QString tel,QString password);

    void slot_dealData(uint sock,char*buf,int nlen);

    void slot_registerCommit(QString,QString,QString);

    //网络信息处理
    //登录回复
    void slot_dealLoginRs(uint sock,char*buf,int nlen);
    //注册回复
    void slot_dealRegisterRs(uint sock,char*buf,int nlen);
    //创建房间回复
    void slot_dealCreateRoomRs(uint sock,char*buf,int nlen);
    //加入房间回复
    void slot_dealJoinRoomRs(uint sock,char*buf,int nlen);
    //房间成员处理
    void slot_dealRoomMemberRs(uint sock,char*buf,int nlen);

    void slot_dealLeaveRoomRs(uint sock,char*buf,int nlen);

    void slot_dealAudioFreamRq(uint sock,char*buf,int nlen);

    void slot_dealVideoFreamRq(uint sock,char*buf,int nlen);
    //发送视频帧
    void slot_sendVideoFrame(QImage img);

    void slot_createRoom();

    void slot_joinRoom();

    void slot_quitRoom();

    void slot_startAudio();

    void slot_pauseAudio();

    void slot_pauseVideo();

    void slot_startVideo();
    //刷新图片显示
    void slot_refreshVideo(int id,QImage &img);

    //发送音频帧
    void slot_audioFrame(QByteArray ba);

    void slot_pauseScreen();
    void slot_startScreen();

    void slot_SendVideo(char*buf,int nlen);


    // void slot_dealData(uint sock,char*buf,int nlen);

private:
    WeChatDialog* m_pWeChatDlg;
    LoginDialog* m_pLoginDlg;
    INetMediator * m_pClient;
    RoomDialog * m_pRoomdialog;
    QString m_serverIP;

    //协议映射表
    PFUN m_netPackMap[DEF_PACK_COUNT];


    int m_id;
    int m_roomid;
    QString m_name;
    QMutex m_mutex;

    //音频使用
    //一个采集多个播放
    Audio_Read * m_pAudioRead;
    std::map<int,Audio_Write*> m_mapIDToAudioWrite;

    //视频采集
    VideoRead * m_pvideoRead;
    //屏幕采集
    ScreenRead* m_pscreenRead;

    QSharedPointer<SendVideoWorker> m_psendvideeoWorker;
};


class SendVideoWorker:public ThreadWorker{
    Q_OBJECT
public slots:
    void slot_SendVideo(char* buf,int nlen){
        Ckernel::GetInstance()->slot_SendVideo(buf,nlen);
    }
};

#endif // CKERNEL_H
