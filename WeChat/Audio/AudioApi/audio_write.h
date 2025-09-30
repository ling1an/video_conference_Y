#ifndef AUDIO_WRITE_H
#define AUDIO_WRITE_H

#include <QObject>
#include <QAudioOutput>
#include <QAudioFormat>
#include <QMessageBox>
#include <qdebug.h>
//#include <speex/speex.h>
#include <speex/include/speex.h>
class Audio_Write : public QObject
{
    Q_OBJECT
public:
    explicit Audio_Write(QObject *parent = nullptr);
    ~Audio_Write();

public slots:
    void slot_net_rx(QByteArray ba);

private:
    QAudioOutput* audio_out = nullptr;
    QIODevice* myBuffer_out = nullptr;
    QAudioFormat format;

    // Speex相关
    SpeexBits bits_dec;
    void *Dec_State;
};

#endif // AUDIO_WRITE_H
