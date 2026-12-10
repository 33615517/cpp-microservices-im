#ifndef SOUNDRECORDER_H
#define SOUNDRECORDER_H

#include <QObject>
#include <QStandardPaths>
#include <QFile>
#include <QAudioSource>
#include <QAudioSink>
#include <QMediaDevices>

/// 编辑区和语音气泡共用的音频对象。录音写入临时文件，播放从临时文件读取，结束时发出 Qt 信号。
class SoundRecorder : public QObject
{
    Q_OBJECT
public:
    const QString RECORD_PATH = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/sound/tmpRecord.pcm";  ///< 本次录音写入的位置，录音完成信号把路径交给编辑区。
    const QString PLAY_PATH = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/sound/tmpPlay.pcm";  ///< 播放前暂存收到的语音内容的位置。

public:
    static SoundRecorder* getInstance();

    /////////////////////////////////////////////////
    /// 录制语音语音
    /////////////////////////////////////////////////
    // 开始录制
    void startRecord();
    // 停止录制
    void stopRecord();

private:
    static SoundRecorder* instance;  ///< 各窗口通过 getInstance 取得的共享对象。
    explicit SoundRecorder(QObject *parent = nullptr);

    QFile soundFile;  ///< 录音时打开给输入设备写入 PCM 样本的文件。
    QAudioSource* audioSource;  ///< 从输入设备采集音频并写到录音文件。

    /////////////////////////////////////////////////
    /// 播放语音
    /////////////////////////////////////////////////
public:
    // 开始播放
    void startPlay(const QByteArray& content);
    // 停止播放
    void stopPlay();

private:
    QAudioSink *audioSink;  ///< 从播放文件读取 PCM 字节送到输出设备。
    QMediaDevices *outputDevices;  ///< 用于获取默认音频输出设备。
    QAudioDevice outputDevice;  ///< 实际用于构建播放器的输出设备。
    QFile inputFile;  ///< 播放器读取的临时文件，与录音的输出文件分开。

signals:
    // 录制完毕后发送这个信号
    /// 录音已关闭，path 指向可读取的 PCM 文件。已连接的槽包括 MessageEditArea::sendSpeech。
    void soundRecordDone(const QString& path);
    // 播放完毕发送这个信号
    /// 播放设备进入空闲状态。已连接的槽包括 MessageContentLabel::playDone。
    void soundPlayDone();

};

#endif // SOUNDRECORDER_H
