#include "videoread.h"
#include<QMessageBox>
#include<QDebug>

VideoRead::VideoRead(QObject *parent) : QObject(parent)
{
    m_timer= new QTimer;
    //connect(m_timer,SIGNAL(timeout()),this,SLOT(slot_getVideoFrame()) );

    m_pVideoWorker=new VideoWorker;
    m_pVideoWorker->slot_setInfo(this);
    connect(m_timer,SIGNAL(timeout()),m_pVideoWorker,SLOT(slot_dowork()) );
}

VideoRead::~VideoRead()
{
    if(m_timer){
        m_timer->stop();
        delete m_timer;
        m_timer=NULL;

    }

    if(m_pVideoWorker){
        //m_timer->stop();
        delete m_pVideoWorker;
        m_pVideoWorker=NULL;

    }
}
//摄像头采集流程
void VideoRead::slot_getVideoFrame()
{

    //qDebug()<<"worker thread::"<<QThread::currentThreadId();

    //从摄像头对象读取数据
    Mat frame;
    if( !cap.read(frame) )
    {
     return;
    }
    //水平镜像一下
    flip(frame, frame, 1);
    //可以加滤镜


    //将 opencv 采集的 BGR 的图片类型转化为 RGB24 的类型
    cvtColor(frame,frame,CV_BGR2RGB);
    //定义 QImage 对象, 用于发送数据以及图片显示
    QImage image ((unsigned const
    char*)frame.data,frame.cols,frame.rows,QImage::Format_RGB888);
    //转化为大小更小的图片
    image = image.scaled( IMAGE_WIDTH,IMAGE_HEIGHT, Qt::KeepAspectRatio );
    //发送图片
    Q_EMIT SIG_sendVideoFrame( image );


}

void VideoRead::slot_openVideo()
{
    if(m_timer->isActive()){
        m_timer->stop();
    }

    qDebug() << "尝试打开摄像头...";
    // 先尝试关闭可能存在的旧连接
    if(cap.isOpened()){
        cap.release();
    }

    // 尝试打开摄像头（0为默认设备）
    bool openSuccess = cap.open(0);
    qDebug() << "摄像头打开结果：" << openSuccess;

    if(!openSuccess){
        QMessageBox::critical(NULL, tr("错误"),
            tr("摄像头无法打开！可能原因：\n1. 已被其他程序占用\n2. 无权限访问\n3. 设备不存在"));
        return;
    }

    // 打开成功，启动定时器
    m_timer->start(1000/FRAME_RATE - 10);
    qDebug() << "摄像头开启成功，定时器启动";
}

void VideoRead::slot_closeVideo()
{
    if(m_timer && m_timer->isActive()){
        m_timer->stop();
    }
    if(cap.isOpened()){
     cap.release();
     // 额外操作：创建一个空的VideoCapture覆盖，确保旧状态被清除
     cap = cv::VideoCapture();
    }
    //取消打勾后清屏
    QImage emptyImg;
    Q_EMIT SIG_sendVideoFrame(emptyImg);
}
