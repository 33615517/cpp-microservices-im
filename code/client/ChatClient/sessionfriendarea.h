#ifndef SESSIONFRIENDAREA_H
#define SESSIONFRIENDAREA_H

#include <QWidget>
#include <QScrollArea>
#include <QLabel>

//////////////////////////////////////////////////////////
/// 滚动区域中的 Item 的类型
//////////////////////////////////////////////////////////

enum ItemType
{
    SessionItemType,
    FriendItemType,
    ApplyItemType
};

//////////////////////////////////////////////////////////
/// 整个滚动区域的实现
//////////////////////////////////////////////////////////

/// 主窗口中间的滚动列表。根据当前标签创建会话、好友或申请条目，并处理选中位置。
class SessionFriendArea : public QScrollArea
{
    Q_OBJECT
public:
    explicit SessionFriendArea(QWidget *parent = nullptr);

    // 清空该区域中所有的 item
    void clear();

    // 添加一个 item 到该区域中, itemType 表示添加哪种 item, id 跟着不同的 itemType 有不同的含义.
    // 如果是 SessionItem, id 就是 chatSessionId
    // 如果是 FriendItem / ApplyItem, id 就是 userId
    void addItem(ItemType itemType, const QString &id, const QIcon &avatar, const QString &name, const QString &text);

    // 选中某个指定的 item, 通过 index 下标来进行选择
    void clickItem(int index);

private:
    // 后续往 container 内部的 layout 中添加元素, 就能够触发 QScrollArea 滚动效果.
    QWidget *container; ///< 滚动区的内容部件，各条记录排在它的布局里。

signals:
};

//////////////////////////////////////////////////////////
/// 滚动区域中的 Item 的实现
//////////////////////////////////////////////////////////

/// 列表条目的公共基类。处理点击、选中和悬停绘制，具体打开什么由派生类的 active 决定。
class SessionFriendItem : public QWidget
{
    Q_OBJECT
public:
    SessionFriendItem(QWidget *owner, const QIcon &avatar, const QString &name, const QString &text);

    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;

    void select();
    // active 函数期望实现 Item 被点击之后的业务逻辑.
    virtual void active();

private:
    // owner 就指向了上述的 SessionFriendArea
    QWidget *owner; ///< 条目所属的容器，点击时通过它协调列表中的选择。

    // 这个变量用来表示当前 Item 是否是 "选中" 状态
    bool selected = false; ///< 当前行是否被选中，重绘时用来决定背景。

protected:
    // 让这个成员被子类访问
    QLabel *messageLabel; ///< 条目的第二行说明，可随最近消息变化而刷新。
};

//////////////////////////////////////////////////////////
/// 会话 Item 的实现
//////////////////////////////////////////////////////////

class SessionItem : public SessionFriendItem
{
    Q_OBJECT

public:
    SessionItem(QWidget *owner, const QString &chatSessionId, const QIcon &avatar,
                const QString &name, const QString &lastMessage);
    void active() override;


    void updateLastMessage(const QString& chatSessionId);
private:
    // 当前会话 id
    QString chatSessionId;

    // 最后一条消息的文本预览
    QString text;
};


//////////////////////////////////////////////////////////
/// 好友 Item 的实现
//////////////////////////////////////////////////////////

class FriendItem : public SessionFriendItem {
    Q_OBJECT

public:
    FriendItem(QWidget* owner, const QString& userId, const QIcon& avatar, const QString& name,
               const QString& description);

    void active() override;

private:
    // 好友的用户id
    QString userId;
};

//////////////////////////////////////////////////////////
/// 好友申请 Item 的实现
//////////////////////////////////////////////////////////

class ApplyItem : public SessionFriendItem {
    Q_OBJECT

public:
    // 此处不需要显示一个 附加的文本了. 比上面的两个 Item 的构造函数, 少了一个参数
    ApplyItem(QWidget* owner, const QString& userId, const QIcon& avatar, const QString& name);

    void active() override;

    void acceptFriendApply();
    void rejectFriendApply();

private:
    // 申请人的 userId
    QString userId;
};
#endif // SESSIONFRIENDAREA_H
