#ifndef MESSAGEEDITAREA_H
#define MESSAGEEDITAREA_H

#include <QWidget>
#include <QPushButton>
#include <QPlainTextEdit>
#include <QLabel>

#include "model/data.h"

/// 聊天区下方的输入控件。从当前会话取得目标 ID，提交消息，并把收发结果交给上方展示区。
class MessageEditArea : public QWidget
{
    Q_OBJECT
public:
    explicit MessageEditArea(QWidget *parent = nullptr);

    void initSignalSlot();
    void sendTextMessage();
    void addSelfMessage(model::MessageType messageType, const QByteArray& content, const QString& extraInfo);
    void addOtherMessage(const model::Message& message);

    void clickSendImageBtn();
    void clickSendFileBtn();

    void soundRecordPressed();
    void soundRecordReleased();
    void sendSpeech(const QString& path);

private:
    QPushButton* sendImageBtn;  ///< 选择本地图片并向当前会话提交。
    QPushButton* sendFileBtn;  ///< 选择文件，将名字与字节一起交给发送逻辑。
    QPushButton* sendSpeechBtn;  ///< 按下开始录音，松开时结束本条语音。
    QPushButton* showHistoryBtn;  ///< 打开当前聊天的历史查询窗口。
    QPlainTextEdit* textEdit;  ///< 发送文字时读取的多行编辑控件。
    QPushButton* sendTextBtn;  ///< 把编辑框的文字提交给当前会话。
    QLabel* tipLabel;  ///< 显示录音时的操作提示。

signals:
};

#endif // MESSAGEEDITAREA_H
