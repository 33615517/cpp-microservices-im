#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include"messageshowarea.h"
#include <QWidget>
#include<QPushButton>
#include<QLineEdit>
#include<QLabel>
#include"sessionfriendarea.h"
#include"addfrienddialog.h"
#include"messageeditarea.h"
QT_BEGIN_NAMESPACE

QT_END_NAMESPACE

class MainWidget : public QWidget
{
    Q_OBJECT

private:
    static MainWidget* instance;//各窗口通过 getInstance 取得共享对象
    // 对于单例模式来说, 最关键的部分, 不是 "创建实例" , 而是限制别人创建实例.
    MainWidget(QWidget *parent = nullptr);

public:
    static MainWidget* getInstance();
    ~MainWidget() override;

    void closeEvent(QCloseEvent* event) override;
private:
    // 窗口最左侧部分
    QWidget* windowLeft;  ///< 放头像和导航，用来切换中间列表的内容。
    // 窗口中间部分
    QWidget* windowMid;  ///< 放置搜索和条目列表，随活动标签变化。
    // 窗口右侧部分
    QWidget* windowRight;  ///< 承载当前会话的标题、消息记录和输入区。

    // 用户头像
    QPushButton* userAvatar;  ///< 本人头像按钮，资料变化时刷新图标。
    // 会话标签页按钮
    QPushButton* sessionTabBtn;  ///< 选中后加载聊天会话列表。
    // 好友标签页按钮
    QPushButton* friendTabBtn;  ///< 选中后加载好友列表。
    // 好友申请标签页按钮
    QPushButton* applyTabBtn;  ///< 选中后加载待处理好友申请。

    // 用户搜索框
    QLineEdit* searchEdit;  ///< 用户输入的查询文字，查询动作从这里取关键词。
    // 添加好友按钮
    QPushButton* addFriendBtn;  ///< 打开用户搜索及添加好友窗口。

    SessionFriendArea* sessionFriendArea;  ///< 当前标签共用的列表，条目类型由活动标签决定。

    // 显示会话标题
    QLabel* sessionTitleLabel;  ///< 显示当前打开的会话名称。

    // 显示会话详情按钮
    QPushButton* extraBtn;  ///< 打开当前会话对应的单聊或群聊详情。

    // 消息展示区
    MessageShowArea* messageShowArea;  ///< 消息区对象，切换聊天时刷新，来信时追加气泡。

    // 消息编辑区
    MessageEditArea* messageEditArea;  ///< 当前聊天的文字和附件输入区域。

    enum ActiveTab {
        SESSION_LIST,
        FRIEND_LIST,
        APPLY_LIST
    };

    ActiveTab activeTab = SESSION_LIST;  ///< 记录当前标签，决定列表该显示会话、好友还是申请。
public:
    void initMainWindow();
    void initLeftWindow();
    void initMidWindow();
    void initRightWindow();

    void initSignalSlot();
    void initWebsocket();

    void switchTabToSession();
    void switchTabToFriend();
    void switchTabToApply();

    void loadSessionList();
    void loadFriendList();
    void loadApplyList();

    void updateFriendList();
    void updateChatSessionList();
    void updateApplyList();

    void loadRecentMessage(const QString& chatSessionId);
    void updateRecentMessage(const QString& chatSessionId);

    // 点击好友项之后, 切换到会话列表的总的函数. 上方的 switchTabToSession 只是其中的一个环节.
    void switchSession(const QString& userId);

    MessageShowArea* getMessageShowArea();
};
#endif // MAINWIDGET_H
