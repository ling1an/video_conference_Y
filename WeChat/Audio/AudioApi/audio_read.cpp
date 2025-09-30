#include "audio_read.h"

Audio_Read::Audio_Read(QObject *parent) : QObject(parent)
{
    // 初始化音频格式
    format.setSampleRate(8000);
    format.setChannelCount(1);
    format.setSampleSize(16);
    format.setCodec("audio/pcm");
    format.setByteOrder(QAudioFormat::LittleEndian);
    format.setSampleType(QAudioFormat::SignedInt); // 修改为有符号整数
    QAudioDeviceInfo info = QAudioDeviceInfo::defaultInputDevice();
    if (!info.isFormatSupported(format)) {
        QMessageBox::warning(nullptr, "警告", "不支持当前音频格式，将使用最接近的格式");
        format = info.nearestFormat(format);
    }

    m_recordState = audio_state::_Stop;

    // Speex编码器初始化
    speex_bits_init(&bits_enc);
    Enc_State = speex_encoder_init(speex_lib_get_mode(SPEEX_MODEID_NB));

    // 设置质量
    int quality = 8; // 15kbps
    speex_encoder_ctl(Enc_State, SPEEX_SET_QUALITY, &quality);
}

Audio_Read::~Audio_Read()
{
    stop(); // 确保资源被正确释放
    speex_encoder_destroy(Enc_State);
    speex_bits_destroy(&bits_enc);
}

void Audio_Read::start()
{
    if (m_recordState == audio_state::_Record) {
        return; // 已经在录音中
    }

    // 如果之前有实例，先清理
    if (audio_in) {
        delete audio_in;
        audio_in = nullptr;
    }

    audio_in = new QAudioInput(format, this);
    myBuffer_in = audio_in->start();

    if (!myBuffer_in) {
        QMessageBox::critical(nullptr, "错误", "无法启动音频输入");
        return;
    }

    // 连接状态变化信号以便调试
    connect(audio_in, &QAudioInput::stateChanged, this, [=](QAudio::State state) {
        qDebug() << "Audio input state changed:" << state;
    });

    if (!m_timer) {
        m_timer = new QTimer(this);
        connect(m_timer, &QTimer::timeout, this, &Audio_Read::slot_readMore);
    }

    m_timer->start(20);
    m_recordState = audio_state::_Record;
}

void Audio_Read::pause()
{
    if (m_recordState != audio_state::_Record) {
        return;
    }

    if (audio_in) {
        audio_in->stop();
    }

    if (m_timer) {
        m_timer->stop();
    }

    m_recordState = audio_state::_Pause;
}

void Audio_Read::stop()
{
    if (audio_in) {
        audio_in->stop();
        delete audio_in;
        audio_in = nullptr;
    }

    if (m_timer) {
        m_timer->stop();
        delete m_timer;
        m_timer = nullptr;
    }

    myBuffer_in = nullptr;
    m_recordState = audio_state::_Stop;
}

void Audio_Read::slot_readMore()
{
    if (!audio_in || !myBuffer_in) {
        return;
    }

    qint64 len = audio_in->bytesReady();
    if (len < 640) {
        return;
    }

    QByteArray m_buffer(640, 0);
    qint64 l = myBuffer_in->read(m_buffer.data(), 640);

    if (l <= 0) {
        qDebug() << "读取音频数据失败";
        return;
    }

    qDebug() << "读取到的音频数据大小:" << l;

#ifndef USE_SPEEX
    Q_EMIT SIG_audioFrame(m_buffer);
#else
    // Speex编码处理
    char bytes[800] = {0};
    float input_frame1[320];
    char* pInData = m_buffer.data();
    QByteArray frame;

    // 处理第一部分
    short num = 0;
    for (int i = 0; i < 160; i++) {
        num = (uint8_t)pInData[2 * i] | (((uint8_t)pInData[2 * i + 1]) << 8);
        input_frame1[i] = num;
    }

    speex_bits_reset(&bits_enc);
    speex_encode(Enc_State, input_frame1, &bits_enc);
    int nbytes = speex_bits_write(&bits_enc, bytes, 800);
    frame.append(bytes, nbytes);

    // 处理第二部分
    for (int i = 0; i < 160; i++) {
        num = (uint8_t)pInData[2 * i + 320] | (((uint8_t)pInData[2 * i + 1 + 320]) << 8);
        input_frame1[i] = num;
    }

    speex_bits_reset(&bits_enc);
    speex_encode(Enc_State, input_frame1, &bits_enc);
    nbytes = speex_bits_write(&bits_enc, bytes, 800);
    frame.append(bytes, nbytes);

    qDebug() << "编码后的音频数据大小:" << frame.size();
    Q_EMIT SIG_audioFrame(frame);
#endif
}
