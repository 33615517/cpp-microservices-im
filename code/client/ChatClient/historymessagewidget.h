#ifndef HISTORYMESSAGEWIDGET_H
#define HISTORYMESSAGEWIDGET_H

#include <QDialog>
#include <QWidget>
#include <QGridLayout>
#include <QRadioButton>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

#include "model/data.h"

using model::Message;

////////////////////////////////////////////////////////////////////
/// 表示一个历史消息元素
////////////////////////////////////////////////////////////////////

/// 历史记录中的一行。根据 Message 类型选择文本、图片、文件或语音控件。
class HistoryItem : public QWidget {
    Q_OBJECT
public:
    HistoryItem() {}

    static HistoryItem* makeHistoryItem(const Message& message);
};

////////////////////////////////////////////////////////////////////
/// 展示历史消息窗口
////////////////////////////////////////////////////////////////////
/// 编辑区打开的历史消息窗口。按关键词或起止时间查询，将 DataCenter 保存的搜索结果逐条显示。
class HistoryMessageWidget : public QDialog
{
    Q_OBJECT
public:
    HistoryMessageWidget(QWidget* parent);

    // 在窗口中添加一个历史消息
    void addHistoryMessage(const Message& message);

    // 清空窗口中所有的历史消息
    void clear();

    void clickSearchBtn();
    void clickSearchBtnDone();

private:
    // 持有所有的历史消息结果的容器对象
    QWidget* container;  ///< 滚动区的内容部件，各条记录排在它的布局里。

    QLineEdit* searchEdit;  ///< 用户输入的查询文字，查询动作从这里取关键词。
    QRadioButton* keyRadioBtn;  ///< 选择按关键词检索历史消息。
    QRadioButton* timeRadioBtn;  ///< 选择按起止时间检索历史消息。
    QDateTimeEdit* begTimeEdit;  ///< 时间检索的起点，提交时转换成协议时间戳。
    QDateTimeEdit* endTimeEdit;  ///< 时间检索的终点，与起点共同限定查询范围。

    void initScrollArea(QGridLayout* layout);
};

////////////////////////////////////////////////////////////////////
/// 展示图片历史消息
////////////////////////////////////////////////////////////////////

/// 历史记录的图片按钮。按文件 ID 对应下载结果，将字节转换为可显示的图像。
class ImageButton : public QPushButton {
public:
    ImageButton(const QString& fileId, const QByteArray& content);
    void updateUI(const QString& fileId, const QByteArray& content);

private:
    QString fileId;  ///< 网关分配的文件标识，用它匹配异步下载结果。
};

////////////////////////////////////////////////////////////////////
/// 展示文件历史消息
////////////////////////////////////////////////////////////////////

/// 历史记录里的可点击文件名。用文件 ID 匹配下载完成信号，准备好内容后可保存到本地。
class FileLabel : public QLabel {
public:
    FileLabel(const QString& fileId, const QString& fileName);

    void getContentDone(const QString& fileId, const QByteArray& fileContent);

    // 通过这个函数, 来处理鼠标点击操作.
    void mousePressEvent(QMouseEvent* event) override;

private:
    QString fileId;  ///< 网关分配的文件标识，用它匹配异步下载结果。
    QByteArray content;  ///< 本条消息的实际字节，显示、保存或播放时从这里读取。
    QString fileName;  ///< 保存附件时提供给用户的文件名称。
    bool loadDone = false;  ///< 记录当前条目的附件是否就绪，点击时据此处理。
};

////////////////////////////////////////////////////////////////////
/// 展示语音历史消息
////////////////////////////////////////////////////////////////////

/// 历史记录里的语音入口。取得相应文件内容后，点击标签会调用录音播放对象。
class SpeechLabel : public QLabel {
public:
    SpeechLabel(const QString& fileId);

    void getContentDone(const QString& fileId, const QByteArray& content);

    // 通过这个函数处理鼠标点击
    void mousePressEvent(QMouseEvent* event) override;

private:
    QString fileId;  ///< 网关分配的文件标识，用它匹配异步下载结果。
    QByteArray content;  ///< 本条消息的实际字节，显示、保存或播放时从这里读取。
    bool loadDone = false;  ///< 记录当前条目的附件是否就绪，点击时据此处理。
};

#endif // HISTORYMESSAGEWIDGET_H
