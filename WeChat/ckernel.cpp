#include "ckernel.h"
#define NetPackMap(a) m_netPackMap [ a - DEF_PACK_BASE ]
//设置协议映射关系
void Ckernel::setNetPackMap()
{
    memset(m_netPackMap,0,sizeof(m_netPackMap));

    //m_netPackMap[DEF_PACK_LOGIN_RS -_DEF_PACK_BASE]=&Ckernel::slot_dealLoginRs;
    NetPackMap(DEF_PACK_LOGIN_RS)     =&Ckernel::slot_dealLoginRs;
    NetPackMap(DEF_PACK_REGISTER_RS)  =&Ckernel::slot_dealRegisterRs;
    NetPackMap(DEF_PACK_CREATEROOM_RS)  =&Ckernel::slot_dealCreateRoomRs;
    NetPackMap(DEF_PACK_JOINROOM_RS)  =&Ckernel::slot_dealJoinRoomRs;
    NetPackMap(DEF_PACK_ROOM_MEMBER)  =&Ckernel::slot_dealRoomMemberRs;
    NetPackMap(DEF_PACK_LEAVEROOM_RS)  =&Ckernel::slot_dealLeaveRoomRs;
    NetPackMap(DEF_PACK_AUDIO_FRAME)  =&Ckernel::slot_dealAudioFreamRq;
    NetPackMap(DEF_PACK_VIDEO_FRAME)  =&Ckernel::slot_dealVideoFreamRq;


}
//初始化配置
void Ckernel::initConfig()
{
    m_serverIP=_DEF_SERVER_IP;
    //路径设置

    QString path=QApplication::applicationDirPath()+"/config.ini";
    QFileInfo info(path);
    qDebug() << "path:" << path;

    //判断是否存在
    if(info.exists()){
        //打开配置文件
        QSettings settings(path,QSettings::IniFormat,NULL);
        //移动到 ip组
        settings.beginGroup("Net");
        //读取--》赋值
        QVariant ip= settings.value("ip");
        QString strIP = ip.toString();

        //结束
        settings.endGroup();
        if(!strIP.isEmpty()){
            m_serverIP=strIP;

        }
    }else{
        QSettings settings(path,QSettings::IniFormat,NULL);
        //没有配置文件写入默认ip
            settings.beginGroup("Net");
            settings.value("ip",m_serverIP);
            settings.endGroup();
    }
    qDebug()<< m_serverIP;
    //加载配置文件 ip 设置为配置文件中的ip


}

Ckernel::Ckernel(QObject *parent) : QObject(parent)
  ,m_id(0),m_roomid(0)
{

    qDebug()<<"main thread::"<<QThread::currentThreadId();
    setNetPackMap();
    initConfig();

    m_serverIP = "192.168.153.142";
    qDebug() << "connect ip:" << m_serverIP;

    m_pWeChatDlg= new WeChatDialog;
    connect(m_pWeChatDlg,SIGNAL(SIG_close()),this,SLOT(slot_destroy()));
    connect(m_pWeChatDlg,SIGNAL(SIG_createRoom()),this,SLOT(slot_createRoom()));
    connect(m_pWeChatDlg,SIGNAL(SIG_joinRoom()),this,SLOT(slot_joinRoom()));


    //m_pWeChatDlg->show();

    m_pLoginDlg=new LoginDialog;

    connect(m_pLoginDlg,SIGNAL(SIG_loginCommit(QString,QString)),
            this,SLOT(slot_loginCommit(QString,QString)));
    connect(m_pLoginDlg,SIGNAL(SIG_close()),this,SLOT(slot_destroy()));
    m_pLoginDlg->show();
    connect(m_pLoginDlg,SIGNAL(SIG_registerCommit(QString,QString,QString)),
            this,SLOT(slot_registerCommit(QString,QString,QString)));
    m_pLoginDlg->show();

    m_pRoomdialog=new RoomDialog;
    connect(m_pRoomdialog,SIGNAL(SIG_close()),this,SLOT(slot_quitRoom()));
    connect(m_pRoomdialog, SIGNAL(SIG_leaveRoom()), this, SLOT(slot_quitRoom()));

    connect(m_pRoomdialog,SIGNAL(SIG_AudioPause()),this,SLOT(slot_pauseAudio()));
    connect(m_pRoomdialog,SIGNAL(SIG_AudioStart()),this,SLOT(slot_startAudio()));

    connect(m_pRoomdialog,SIGNAL(SIG_VideoPause()),this,SLOT(slot_pauseVideo()));
    connect(m_pRoomdialog,SIGNAL(SIG_VideoStart()),this,SLOT(slot_startVideo()));

    connect(m_pRoomdialog,SIGNAL(SIG_ScreenPause()),this,SLOT(slot_pauseScreen()));
    connect(m_pRoomdialog,SIGNAL(SIG_ScreenStart()),this,SLOT(slot_startScreen()));



    //添加网络

    m_pClient=new TcpClientMediator;


    m_pClient->OpenNet( m_serverIP.toStdString().c_str());

    connect(m_pClient,SIGNAL(SIG_ReadyData(uint,char*,int)),this,SLOT(slot_dealData(uint,char*,int)));

    //创建音频对象
    m_pAudioRead =new Audio_Read;

    connect(m_pAudioRead,SIGNAL(SIG_audioFrame(QByteArray)),this,SLOT(slot_audioFrame(QByteArray)));

    //添加视频对象

    m_pvideoRead=new VideoRead;
    connect(m_pvideoRead,SIGNAL(SIG_sendVideoFrame(QImage)),this,SLOT(slot_sendVideoFrame(QImage)));

    m_pscreenRead=new ScreenRead;
    connect(m_pscreenRead,SIGNAL(SIG_getScreenFrame(QImage)),this,SLOT(slot_sendVideoFrame(QImage)));

    m_psendvideeoWorker=QSharedPointer<SendVideoWorker>(new SendVideoWorker);
    connect(this,SIGNAL(SIG_SendVideo(char*,int)),m_psendvideeoWorker.data(),SLOT(slot_SendVideo(char*,int)));


}


void Ckernel::slot_destroy()
{
    if(m_pWeChatDlg){
        m_pWeChatDlg->hide();
        delete m_pWeChatDlg;
        m_pWeChatDlg=NULL;
    }
    if(m_pLoginDlg){
        m_pLoginDlg->hide();
        delete m_pClient;
        m_pLoginDlg=NULL;
    }
    if(m_pRoomdialog){
        m_pRoomdialog->hide();
        delete m_pRoomdialog;
        m_pRoomdialog=NULL;
    }
    if(m_pAudioRead){
        m_pAudioRead->pause();
        delete m_pAudioRead;
        m_pAudioRead=NULL;
    }
    if(m_pvideoRead){
        m_pvideoRead->slot_closeVideo(); // 先关闭视频
        delete m_pvideoRead;
        m_pvideoRead=NULL;
    }
    if(m_pClient){
        m_pClient->CloseNet();
        delete m_pClient;
        m_pClient=NULL;
    }
    exit(0);
}

#define MD5_KEY (1234) //只有自己知道的MD5后缀现在所有发出的信息都自动带上后缀 “_1234”
static std::string GetMD5(QString value)
{
    QString str= QString("%1_%2").arg(value).arg(MD5_KEY);
    std::string strsrc=str.toStdString();
    MD5 md5(strsrc);
    return md5.toString();
}


//提交登录信息
void Ckernel::slot_loginCommit(QString tel, QString password)
{
    std::string strTel=tel.toStdString();
    //std::string strPass=password.toStdString();

    STRU_LOGIN_RQ rq;
    strcpy(rq.m_tel,strTel.c_str());

    std::string strPassMD5=GetMD5(password);

    qDebug()<<strPassMD5.c_str();

    strcpy(rq.m_password,strPassMD5.c_str());

    int len=strlen(rq.m_password);
    MD5 md5(rq.m_password,len);
    strPassMD5=md5.toString();
    qDebug()<<strPassMD5.c_str();

    m_pClient->SendData(0,(char*)&rq,sizeof(rq));
}




//网络处理
void Ckernel::slot_dealData(uint sock, char *buf, int nlen)
{
    qDebug() << __func__ << " called with sock:" << sock << " nlen:" << nlen;
    if (!buf) {  // 检查空指针
        qDebug() << "Invalid buffer in slot_dealData";
        return;
    }

    int type=*(int*)buf;
    if(type>=DEF_PACK_BASE && type<DEF_PACK_BASE+DEF_PACK_COUNT)
    {
        // 取得协议头，根据协议映射关系，找到函数指针
        PFUN pf=NetPackMap(type);
        if(pf){
            (this->*pf)(sock,buf,nlen);
        }
    }

    // 确保buf是通过new[]分配的，并且只删除一次
    delete[] buf;
    buf = nullptr;  // 避免野指针
}

//void Ckernel::slot_dealData(uint sock, char *buf, int nlen)
//{
//     qDebug() << __func__ << " called with sock:" << sock << " nlen:" << nlen;
//    int type=*(int*)buf;
//    if(type>=DEF_PACK_BASE && type<DEF_PACK_BASE+DEF_PACK_COUNT)
//    {
//       //取得协议头，根据协议映射关系，找到函数指针

//       PFUN pf=NetPackMap(type);
//       if(pf){
//           (this->*pf)(sock,buf,nlen);

//       }
//        delete[] buf;
//    }

//}
//发送注册请求
void Ckernel::slot_registerCommit(QString tel, QString password, QString name)
{
    std::string strTel=tel.toStdString();
    //std::string strPass=password.toStdString();

    std::string strName=name.toStdString();

    STRU_REGISTER_RQ rq;
    strcpy(rq.m_tel,strTel.c_str());

    std::string strPassMD5=GetMD5(password);

    qDebug()<<strPassMD5.c_str();

    strcpy(rq.m_name,strName.c_str());

    strcpy(rq.m_password,strPassMD5.c_str());

    m_pClient->SendData(0,(char*)&rq,sizeof(rq));

    //QMessageBox::information(nullptr, "测试", "注册请求已发送，等待服务器响应");

}
// 登录回复处理
void Ckernel::slot_dealLoginRs(uint sock, char *buf, int nlen)
{
    qDebug()<<__func__;
    //拆包
    STRU_LOGIN_RS* rs=(STRU_LOGIN_RS*)buf;
    //根据不同结得到不同的信息
    switch (rs->m_lResult) {
    case user_not_exist:
        QMessageBox::about(m_pLoginDlg,"提示","用户不存在,注册失败");
        break;
    case password_error:
        QMessageBox::about(m_pLoginDlg,"提示","密码错误，登录失败");
        break;
    case login_success:
    {
        //QString strName=QString("用户[%1]登录成功").arg(rs->m_name);
        //QMessageBox::about(m_pLoginDlg,"提示",strName);
        m_name=QString::fromStdString(rs->m_name);
        m_pWeChatDlg->setInfo(m_name);

        m_id=rs->m_UserID;
        //ui跳转
        m_pLoginDlg->hide();
        m_pWeChatDlg->showNormal();
    }
        break;
    }

    //根据返回结果得到不同的信息



}
// 注册回复处理
void Ckernel::slot_dealRegisterRs(uint sock, char *buf, int nlen)
{
    qDebug() << __func__ << " called";

    STRU_REGISTER_RS*rs=(STRU_REGISTER_RS*)buf;
    //根据不同的结果 弹出不同的提示框
    switch(rs->m_result){
    case tel_is_exist:
        QMessageBox::about(m_pLoginDlg,"提示","手机号已存在,注册失败");
        break;
    case register_success:
        QMessageBox::about(m_pLoginDlg,"提示","注册成功");
        break;
    case name_is_exist:
        QMessageBox::about(m_pLoginDlg,"提示","昵称已存在,注册失败");
        break;
    //default:break;
    }
}
//创建房间回复处理
void Ckernel::slot_dealCreateRoomRs(uint sock, char *buf, int nlen)
{
    //拆包
    STRU_CREATEROOM_RS*rs=(STRU_CREATEROOM_RS*)buf;

    //房间号 显示到界面 跳转
    rs->m_RoomId;
    //服务器没有把个人信息发送给你，你作为第一个进入房间的
    m_pRoomdialog->slot_setInfo(QString::number( rs->m_RoomId));

    //吧自己的信息放到房间里
    UserShow*user=new UserShow;
    connect(user,SIGNAL(SIG_itemClicked(int,QString)),m_pRoomdialog,SLOT(slot_setBigEmgId(int,QString)));
    user->slot_setInfo(m_id,m_name);

    m_pRoomdialog->slot_addUserShow(user);

    m_roomid =rs->m_RoomId;
    //m_pRoomdialog
    m_pRoomdialog->showNormal();
    //qDebug() << "创建者ID：" << m_name; // 若输出0或无效值，说明登录时未正确设置

    //音频初始化
    m_pRoomdialog->slot_setAudioCheck(false);
    //视频初始化
    //m_pRoomdialog->slot_setVideoCheck(false);  // 未勾选
    //m_pRoomdialog->ui->cb_video->setEnabled(true);  // 强制可交互




}

void Ckernel::slot_dealJoinRoomRs(uint sock, char *buf, int nlen)
{
    //拆包
    STRU_JOINROOM_RS *rs=(STRU_JOINROOM_RS*)buf;

    //根据结果显示 失败 or 成功 roomid设置
    if(rs->m_lResult==0){
        QMessageBox::about(m_pWeChatDlg,"提示","房间id不存在，加入失败");
        return;
    }

    //房间号 显示到界面 跳转

    m_pRoomdialog->slot_setInfo(QString::number(rs->m_RoomId));
    //把自己的信息放到房间里做显示
    m_roomid=rs->m_RoomId;
    m_pRoomdialog->showNormal();

    // 在 slot_dealJoinRoomRs() 中添加
    qDebug() << "加入房间成功，roomId=" << rs->m_RoomId;
    m_roomid = rs->m_RoomId;
    qDebug() << "当前m_roomid=" << m_roomid;
}

void Ckernel::slot_dealRoomMemberRs(uint sock, char *buf, int nlen)
{
    //拆包
    STRU_ROOM_MEMBER_RQ *rq=(STRU_ROOM_MEMBER_RQ *)buf;
//    rq->m_UserId;
//    rq->m_szUser;
    //m_pRoomdialog->m_mapIDToUserShow
    //跳过已经存在的用户
    if (m_pRoomdialog->m_mapIDToUserShow.find(rq->m_UserId) !=
          m_pRoomdialog->m_mapIDToUserShow.end()) {
          qDebug() << "用户" << rq->m_UserId << "已在列表中，跳过重复添加";
          return;
      }

    //创建用户对应的控件
    //qDebug()<<"1111";
    UserShow*user=new UserShow;

    user->slot_setInfo(rq->m_UserId,QString::fromStdString(rq->m_szUser));
    m_pRoomdialog->slot_addUserShow(user);
    connect(user,SIGNAL(SIG_itemClicked(int,QString)),m_pRoomdialog,SLOT(slot_setBigEmgId(int,QString)));
    //音频的内容
    Audio_Write* aw=NULL;
    //为每个人创建一个播放音频的对象
    if(m_mapIDToAudioWrite.count(rq->m_UserId)==0){
        aw=new Audio_Write;
        m_mapIDToAudioWrite[rq->m_UserId]=aw;
    }
    //视频的内容
}

void Ckernel::slot_dealLeaveRoomRs(uint sock, char *buf, int nlen)
{
    STRU_LEAVEROOM_RQ *rq=(STRU_LEAVEROOM_RQ*)buf;
    qDebug()<<"leave";
    //把这个人从ui上面去掉
    if(rq->m_RoomId==m_roomid){
        m_pRoomdialog->slot_removeUserShow(rq->m_nUserId);
    }
    if(m_mapIDToAudioWrite.count(rq->m_nUserId)>0){
        Audio_Write* pAw=m_mapIDToAudioWrite[rq->m_nUserId];
        m_mapIDToAudioWrite.erase(rq->m_nUserId);
        delete pAw;

    }
    qDebug() << "收到离开通知：用户ID=" << rq->m_nUserId << "房间ID=" << rq->m_RoomId
             << "当前房间ID=" << m_roomid;

}

void Ckernel::slot_dealAudioFreamRq(uint sock, char *buf, int nlen)
{
    if (!buf) return;  // 检查空指针

    QMutexLocker locker(&m_mutex);  // 加锁保护共享数据

    char*tmp=buf;
    // 反序列
    int userId;
    int roomId;
    // 跳过type
    tmp+=sizeof(int);

    userId=*(int*)tmp;
    tmp+=sizeof(int);

    roomId=*(int*)tmp;
    tmp+=sizeof(int);

    // 跳过关于时间的字符
    tmp+=sizeof(int)*3;  // 简化代码

    int nbuffLen=nlen-6*sizeof(int);
    if (nbuffLen <= 0 || nbuffLen > nlen) {  // 检查缓冲区长度有效性
        qDebug() << "Invalid buffer length in slot_dealAudioFreamRq";
        return;
    }

    QByteArray ba(tmp,nbuffLen);
    if(m_roomid==roomId){
        if(m_mapIDToAudioWrite.count(userId)>0){
            Audio_Write*aw=m_mapIDToAudioWrite[userId];
            aw->slot_net_rx(ba);
        }
    }
}

void Ckernel::slot_dealVideoFreamRq(uint sock, char *buf, int nlen)
{
    char*tmp=buf;

    tmp+=sizeof(int);
    int userId =*(int*) tmp;
    tmp+=sizeof(int);
    int roomId =*(int*) tmp;
    tmp+=sizeof(int);

    //跳过时间
    tmp+=sizeof(int);

    tmp+=sizeof(int);

    tmp+=sizeof(int);

    int datalen=nlen-6*(sizeof(int));
    QByteArray bt(tmp,datalen);
    QImage img;
    img.loadFromData(bt);

    if(m_roomid==roomId){

        m_pRoomdialog->slot_refreshUser(userId,img);
    }
}


#include<QBuffer>
void Ckernel::slot_sendVideoFrame(QImage img)
{
    //显示图片
    slot_refreshVideo(m_id,img);
    //亚索
    //压缩图片从RGB24格式压缩到JPEG格式发送出去
    QByteArray ba;
    QBuffer qbuf(&ba);
    img.save(&qbuf,"JPEG",50);
    //使用ba对象，可以获取图片对应的缓冲区
    //可以种ba.data(),ba.size()讲缓冲区发送出去
    //视频帧成员描述
    // int type;
    // int userId;
    // int roomId;
    // int min;
    // int sec;
    // int msec;
    // QBYteArray videoFrame;

    int nPackSize =6*sizeof(int)+ba.size();
    char* buf=new char[nPackSize];
    char* tmp=buf;

    *(int *)tmp=DEF_PACK_VIDEO_FRAME;
    tmp+=sizeof(int);

    *(int *)tmp=m_id;
    tmp+=sizeof(int);

    *(int *)tmp=m_roomid;
    tmp+=sizeof(int);

    //用于延迟过久舍弃一些帧的参考时间
    QTime tm=QTime::currentTime();
    *(int *)tmp=tm.minute();
    tmp+=sizeof(int);

    *(int *)tmp=tm.second();
    tmp+=sizeof(int);

    *(int *)tmp=tm.msec();
    tmp+=sizeof(int);


    memcpy(tmp,ba.data(),ba.size());

    //将视频发送变为一个信号，发送到另一个线程执行
//    m_pClient->SendData(0,buf,nPackSize);
//    //写视频帧
//    delete[] buf;

    Q_EMIT SIG_SendVideo( buf, nPackSize);


}


//创建房间槽函数
void Ckernel::slot_createRoom()
{
    //判断是否在房间内
    if(m_roomid!=0){
        QMessageBox::about(m_pWeChatDlg,"提示","在房间内无法创建");
        return;
    }
    //发命令
    STRU_CREATEROOM_RQ rq;
    rq.m_UserId=m_id;
    m_pClient->SendData(0,(char*)&rq,sizeof(rq));

}
//加入房间槽函数
void Ckernel::slot_joinRoom()
{
    //判断是否在房间内 m_roomid
    if(m_roomid!=0){
        QMessageBox::about(m_pWeChatDlg,"提示","在房间内无法创建");
        return;
    }
    //弹窗 填房间号，密码
    QString strRoom=QInputDialog::getText(m_pWeChatDlg,"加入房间","请输入房间号");
    QRegExp exp("[0-9]\{1,8\}");

    if(!exp.exactMatch(strRoom)){

        QMessageBox::about(m_pWeChatDlg,"提示","房间号输入不合法,长度不超过8的数字");
        return;
    }
    qDebug()<<strRoom;
    //发命令加入房间
    STRU_JOINROOM_RQ rq;
    rq.m_UserId=m_id;
    rq.m_RoomId=strRoom.toInt();

    m_pClient->SendData(0,(char*)&rq,sizeof(rq));
}

//退出房间
void Ckernel::slot_quitRoom()
{
    //m_roomid=0;
    //发退出包
    STRU_LEAVEROOM_RQ rq;
    rq.m_nType=DEF_PACK_LEAVEROOM_RQ;
    rq.m_nUserId=m_id;
    rq.m_RoomId=m_roomid;
    std::string name=m_name.toStdString();
    strcpy(rq.szUserName,name.c_str());
    m_pClient->SendData(0,(char*)&rq,sizeof(rq));

    //关掉音频和视频
    m_pAudioRead->pause();
    m_pvideoRead->slot_closeVideo();
    m_pscreenRead->slot_closeVideo();

    m_pRoomdialog->slot_setAudioCheck(false);
    m_pRoomdialog->slot_setVideoCheck(false);
    m_pRoomdialog->slot_setScreenCheck(false);

    //回收资源
    for(auto ite=m_mapIDToAudioWrite.begin();ite!=m_mapIDToAudioWrite.end();){
        Audio_Write*pWrite=ite->second;
        ite=m_mapIDToAudioWrite.erase(ite);
        delete pWrite;

    }
    m_pRoomdialog->slot_clearUserShow();
    m_roomid=0;

}

void Ckernel::slot_startAudio()
{
    m_pAudioRead->start();
}

void Ckernel::slot_pauseAudio()
{
    m_pAudioRead->pause();
}

void Ckernel::slot_pauseVideo()
{

    m_pvideoRead->slot_closeVideo();
}

void Ckernel::slot_startVideo()
{
    m_pvideoRead->slot_openVideo();
}


void Ckernel::slot_refreshVideo(int id,QImage &img)
{
    m_pRoomdialog->slot_refreshUser(id,img);
}

//发送音频帧
// 发送音频帧时使用智能指针或更安全的内存管理
void Ckernel::slot_audioFrame(QByteArray ba)
{
    int nPackSize=6*sizeof(int)+ba.size();
    if (nPackSize <= 0) return;  // 检查有效大小

    char*buf=new(std::nothrow) char[nPackSize];  // 使用nothrow避免抛出异常
    if (!buf) {  // 检查内存分配是否成功
        qDebug() << "Memory allocation failed in slot_audioFrame";
        return;
    }

    char*tmp=buf;
    // 序列化
    int type = DEF_PACK_AUDIO_FRAME;
    int userId = m_id;
    int roomId = m_roomid;

    if (roomId == 0) {  // 检查是否在房间内
        delete[] buf;
        return;
    }

    QTime tm=QTime::currentTime();
    int min=tm.minute();
    int sec=tm.second();
    int msec=tm.msec();

    *(int*)tmp=type;
    tmp+=sizeof(int);

    *(int*)tmp=userId;
    tmp+=sizeof(int);

    *(int*)tmp=roomId;
    tmp+=sizeof(int);

    *(int*)tmp=min;
    tmp+=sizeof(int);

    *(int*)tmp=sec;
    tmp+=sizeof(int);

    *(int*)tmp=msec;
    tmp+=sizeof(int);

    memcpy(tmp,ba.data(),ba.size());
    //SendData是一个阻塞函数，如果服务器接受缓冲期由于数据量大，没及时取走缓冲区数据
    //滑动窗口变小，send函数阻塞，影响用户界面响应，出现未响应问题


    m_pClient->SendData(0,buf,nPackSize);
    delete[] buf;  // 立即释放，因为SendData应该已经复制了数据
}

void Ckernel::slot_pauseScreen()
{

    m_pscreenRead->slot_closeVideo();
}

void Ckernel::slot_startScreen()
{
    m_pscreenRead->slot_openVideo();
}



//多线程发送视频
void Ckernel::slot_SendVideo(char *buf, int nlen)
{
    char* tmp=buf;
    tmp+=sizeof(int);
    tmp+=sizeof(int);
    tmp+=sizeof(int);
    //吧id什么的跳过去
    int min=*(int*)tmp;
    tmp+=sizeof(int);
    int sec=*(int*)tmp;
    tmp+=sizeof(int);
    int msec=*(int*)tmp;
    tmp+=sizeof(int);
    //当前时间
    QTime ctm=QTime::currentTime();
    //数据包时间
    QTime tm(ctm.hour(),min,sec,msec);
    //发送数据包延迟超过300ms直接舍弃
    if(tm.msecsTo(ctm)>300){
        qDebug()<<"舍弃了";
        delete[] buf;
        return;

    }

    m_pClient->SendData(0,buf,nlen);
    delete[] buf;
}
