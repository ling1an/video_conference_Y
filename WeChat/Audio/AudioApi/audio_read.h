#ifndef AUDIO_READ_H
#define AUDIO_READ_H

#include <QObject>
#include <QAudioInput>
#include <QAudioFormat>
#include <QTimer>
#include <QBuffer>
#include <QMessageBox>
#include <qdebug.h>
//#include <speex/speex.h>
#include <speex/include/speex.h>
enum audio_state {
    _Stop,
    _Record,
    _Pause
};

class Audio_Read : public QObject
{
    Q_OBJECT
public:
    explicit Audio_Read(QObject *parent = nullptr);
    ~Audio_Read();

    void start();
    void pause();
    void stop(); // 添加stop方法

signals:
    void SIG_audioFrame(QByteArray frame);

private slots:
    void slot_readMore();

private:
    QAudioInput* audio_in = nullptr;
    QIODevice* myBuffer_in = nullptr;
    QAudioFormat format;
    audio_state m_recordState;
    QTimer* m_timer = nullptr;

    // Speex相关
    SpeexBits bits_enc;
    void *Enc_State;
};

#endif // AUDIO_READ_H
