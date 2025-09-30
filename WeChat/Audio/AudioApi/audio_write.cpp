#include "audio_write.h"

Audio_Write::Audio_Write(QObject *parent) : QObject(parent)
{
    // 初始化音频格式，与输入保持一致
    format.setSampleRate(8000);
    format.setChannelCount(1);
    format.setSampleSize(16);
    format.setCodec("audio/pcm");
    format.setByteOrder(QAudioFormat::LittleEndian);
    format.setSampleType(QAudioFormat::SignedInt); // 修改为有符号整数

    // 使用正确的输出设备检查格式
    QAudioDeviceInfo info = QAudioDeviceInfo::defaultOutputDevice();
    if (!info.isFormatSupported(format)) {
        QMessageBox::warning(nullptr, "警告", "不支持当前音频输出格式，将使用最接近的格式");
        format = info.nearestFormat(format);
    }

    audio_out = new QAudioOutput(format, this);
    myBuffer_out = audio_out->start();

    if (!myBuffer_out) {
        QMessageBox::critical(nullptr, "错误", "无法启动音频输出");
        return;
    }

    // 连接状态变化信号以便调试
    connect(audio_out, &QAudioOutput::stateChanged, this, [=](QAudio::State state) {
        qDebug() << "Audio output state changed:" << state;
    });

    // Speex解码器初始化
    speex_bits_init(&bits_dec);
    Dec_State = speex_decoder_init(speex_lib_get_mode(SPEEX_MODEID_NB));
}

Audio_Write::~Audio_Write()
{
    if (audio_out) {
        audio_out->stop();
        delete audio_out;
    }
    speex_decoder_destroy(Dec_State);
    speex_bits_destroy(&bits_dec);
}

void Audio_Write::slot_net_rx(QByteArray ba)
{
    if (!audio_out || !myBuffer_out) {
        return;
    }

    // 检查音频输出是否处于活跃状态
    if (audio_out->state() != QAudio::ActiveState) {
        myBuffer_out = audio_out->start();
        if (!myBuffer_out) {
            qDebug() << "无法重启音频输出";
            return;
        }
    }

#ifndef USE_SPEEX
    qint64 written = myBuffer_out->write(ba.data(), ba.size());
    qDebug() << "写入的音频数据大小:" << written;
#else
    // Speex解码处理
    char bytes[800] = {0};
    float output_frame1[320] = {0};
    char buf[640] = {0};
    int ba_len = ba.length();

    if (ba_len % 2 != 0) {
        qDebug() << "无效的音频数据长度";
        return;
    }

    // 处理第一部分
    memcpy(bytes, ba.data(), ba_len / 2);
    speex_bits_reset(&bits_dec);
    speex_bits_read_from(&bits_dec, bytes, ba_len / 2);
    int error = speex_decode(Dec_State, &bits_dec, output_frame1);

    if (error != 0) {
        qDebug() << "第一部分解码错误:" << error;
    }

    // 转换为小端格式
    short num = 0;
    for (int i = 0; i < 160; i++) {
        num = static_cast<short>(output_frame1[i]);
        buf[2 * i] = num & 0xFF;
        buf[2 * i + 1] = (num >> 8) & 0xFF;
    }

    // 处理第二部分
    memcpy(bytes, ba.data() + ba_len / 2, ba_len / 2);
    speex_bits_reset(&bits_dec);
    speex_bits_read_from(&bits_dec, bytes, ba_len / 2);
    error = speex_decode(Dec_State, &bits_dec, output_frame1);

    if (error != 0) {
        qDebug() << "第二部分解码错误:" << error;
    }

    // 转换为小端格式
    for (int i = 0; i < 160; i++) {
        num = static_cast<short>(output_frame1[i]);
        buf[2 * i + 320] = num & 0xFF;
        buf[2 * i + 1 + 320] = (num >> 8) & 0xFF;
    }

    qint64 written = myBuffer_out->write(buf, 640);
    qDebug() << "解码后写入的音频数据大小:" << written;
#endif
}
