#ifndef MESSAGESHOWAREA_H
#define MESSAGESHOWAREA_H

#include <QScrollArea>
#include <QWidget>
#include <QLabel>
#include <QPushButton>

#include "model/data.h"

// .h 文件中不宜进行 using namespace xxxx
using model::Message;

////////////////////////////////////////////////////////
/// 表示消息展示区
////////////////////////////////////////////////////////
/// 主窗口右侧的消息滚动区。按顺序摆放 MessageItem，切换会话时可清空并重新填充。
class MessageShowArea : public QScrollArea
{
    Q_OBJECT
public:
    MessageShowArea();

    // 尾插
    void addMessage(bool isLeft, const Message& message);
    // 头插
    void addFrontMessage(bool isLeft, const Message& message);
    // 清空消息
    void clear();
    // 滚动到末尾
    void scrollToEnd();

private:
    QWidget* container;  ///< 滚动区的内容部件，各条记录排在它的布局里。
};

////////////////////////////////////////////////////////
/// 表示一个消息元素
/// 这个里面要能同时支持 文本消息, 图片消息, 文件消息, 语音消息.
/// 当前先只考虑文本消息. 另外几个后续慢慢添加.
////////////////////////////////////////////////////////

/// 负责排版一条聊天记录。把头像、昵称与相应类型的气泡组合在一行，由 MessageShowArea 加入列表。
class MessageItem : public QWidget {
    Q_OBJECT

public:
    // 此处的 isLeft 表示这个 Item 是否是一个 "左侧消息"
    MessageItem(bool isLeft);

    // 通过 工厂方法 创建 MessageItem 实例
    static MessageItem* makeMessageItem(bool isLeft, const Message& message);

    // 添加工厂函数
    static QWidget* makeTextMessageItem(bool isLeft, const QString& text);
    static QWidget* makeImageMessageItem(bool isLeft, const QString& fileId, const QByteArray& content);
    static QWidget* makeFileMessageItem(bool isLeft, const Message& message);
    static QWidget* makeSpeechMessageItem(bool isLeft, const Message& message);

private:
    bool isLeft;  ///< 根据发送方位置决定气泡朝向及排版。
};

////////////////////////////////////////////////////////
/// 创建类表示 "文本消息" 正文部分
/// 也让这个类表示 "文件消息"
////////////////////////////////////////////////////////

/// 文字、文件和语音共用的气泡控件。根据类型处理绘制、下载、保存、播放及语音转文字。
class MessageContentLabel : public QWidget {
    Q_OBJECT
public:
    // fileName 可以作为 text 的一部分, 传递进来. 不需要单独列一个参数
    MessageContentLabel(const QString& text, bool isLeft, model::MessageType messageType, const QString& fileId,
        const QByteArray& content);

    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

    void updateUI(const QString& fileId, const QByteArray& fileContent);
    void saveAsFile(const QByteArray& content);

    void playDone();

    void contextMenuEvent(QContextMenuEvent* event) override;
    void speechConvertTextDone(const QString& fileId, const QString& text);

private:
    QLabel* label;  ///< 在气泡内呈现文字或附件提示。
    bool isLeft;  ///< 根据发送方位置决定气泡朝向及排版。

    model::MessageType messageType;  ///< 决定点击气泡时执行保存文件、播放语音等哪种操作。
    QString fileId;  ///< 网关分配的文件标识，用它匹配异步下载结果。
    QByteArray content;  ///< 本条消息的实际字节，显示、保存或播放时从这里读取。

    bool loadContentDone = false;  ///< 完成下载后才允许操作气泡里的文件内容。
};

////////////////////////////////////////////////////////
/// 创建类表示 "图片消息" 正文部分
////////////////////////////////////////////////////////

/// 图片消息气泡。已有图片字节时直接显示，仅有文件 ID 时向 DataCenter 请求内容后再更新。
class MessageImageLabel : public QWidget {
    Q_OBJECT

public:
    MessageImageLabel(const QString& fileId, const QByteArray& content, bool isLeft);

    void updateUI(const QString& fileId, const QByteArray& content);
    void paintEvent(QPaintEvent* event);

private:
    QPushButton* imageBtn;  ///< 用下载的图片内容更新按钮图标。

    QString fileId;  		// 该图片在服务器对应的文件 id.
    QByteArray content;		// 图片的二进制数据
    bool isLeft;  ///< 根据发送方位置决定气泡朝向及排版。
};

#endif // MESSAGESHOWAREA_H
