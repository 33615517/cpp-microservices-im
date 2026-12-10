#include "soundrecorder.h"
#include <QDir>
#include <QMediaDevices>

#include "model/data.h"
#include "toast.h"

/////////////////////////////////////////////
/// 单例模式
/////////////////////////////////////////////
SoundRecorder *SoundRecorder::instance = nullptr;

/// 返回共享实例，首次调用时才创建，多个窗口因此使用同一份状态。
SoundRecorder *SoundRecorder::getInstance()
{
    if (instance == nullptr)
    {
        instance = new SoundRecorder();
    }
    return instance;
}

/// 创建音频临时目录，配置 16 kHz、单声道、Int16 的输入输出设备并监听状态变化。
SoundRecorder::SoundRecorder(QObject *parent)
    : QObject{parent}
{
    // 1. 创建目录
    QDir soundRootPath(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
    soundRootPath.mkdir("sound");

    // 2. 初始化录制模块
    soundFile.setFileName(RECORD_PATH);

    QAudioFormat inputFormat;
    inputFormat.setSampleRate(16000);
    inputFormat.setChannelCount(1);
    inputFormat.setSampleFormat(QAudioFormat::Int16);

    QAudioDevice info = QMediaDevices::defaultAudioInput();
    if (!info.isFormatSupported(inputFormat))
    {
        LOG() << "录制设备, 格式不支持!";
        return;
    }

    audioSource = new QAudioSource(inputFormat, this);
    // audioSource 发出 stateChanged 时，SoundRecorder 在回调中在录音停止时读取设备状态。
    connect(audioSource, &QAudioSource::stateChanged, this, [=](QtAudio::State state)
            {
        if (state == QtAudio::StoppedState) {
            // 录制完毕
            if (audioSource->error() != QAudio::NoError) {
                LOG() << audioSource->error();
            }
        } });

    // 3. 初始化播放模块
    outputDevices = new QMediaDevices(this);
    outputDevice = outputDevices->defaultAudioOutput();
    QAudioFormat outputFormat;
    outputFormat.setSampleRate(16000);
    outputFormat.setChannelCount(1);
    outputFormat.setSampleFormat(QAudioFormat::Int16);
    if (!outputDevice.isFormatSupported(outputFormat))
    {
        LOG() << "播放设备, 格式不支持";
        return;
    }
    audioSink = new QAudioSink(outputDevice, outputFormat);

    // audioSink 发出 stateChanged 时，SoundRecorder 在回调中根据播放状态收尾并在空闲时发出播放完成信号。
    connect(audioSink, &QAudioSink::stateChanged, this, [=](QtAudio::State state)
            {
        if (state == QtAudio::IdleState) {
            LOG() << "IdleState";
            this->stopPlay();
            emit this->soundPlayDone();
        } else if (state == QAudio::ActiveState) {
            LOG() << "ActiveState";
        } else if (state == QAudio::StoppedState) {
            LOG() << "StoppedState";
            if (audioSink->error() != QtAudio::NoError) {
                LOG() << audioSink->error();
            }
        } });
}

/// 打开录音临时文件，让输入设备把 PCM 样本写入该文件。
void SoundRecorder::startRecord()
{
    soundFile.open(QIODevice::WriteOnly | QIODevice::Truncate);
    audioSource->start(&soundFile);
}

/// 停止音频输入并关闭文件，用 soundRecordDone 把路径传给编辑区。
void SoundRecorder::stopRecord()
{
    audioSource->stop();
    soundFile.close();
    emit this->soundRecordDone(RECORD_PATH);
}

/// 将传入的语音字节写到播放临时文件，交给 QAudioSink 读取。
void SoundRecorder::startPlay(const QByteArray &content)
{
    if (content.isEmpty())
    {
        Toast::showMessage("数据加载中, 请稍后播放");
        return;
    }
    // 1. 把数据写入到临时文件
    model::writeByteArrayToFile(PLAY_PATH, content);

    // 2. 播放语音
    inputFile.setFileName(PLAY_PATH);
    inputFile.open(QIODevice::ReadOnly);
    audioSink->start(&inputFile);
}

/// 停止音频输出并关闭本次播放的输入文件。
void SoundRecorder::stopPlay()
{
    audioSink->stop();
    inputFile.close();
}
