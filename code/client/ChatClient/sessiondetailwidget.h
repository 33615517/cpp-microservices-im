#ifndef SESSIONDETAILWIDGET_H
#define SESSIONDETAILWIDGET_H

#include <QDialog>
#include <QWidget>
#include <QLabel>

#include "model/data.h"

using model::UserInfo;

/////////////////////////////////////////////
/// 表示一个头像 +  一个名字组合控件
/////////////////////////////////////////////

/// 详情窗口里的一格成员头像和名称，单聊与群聊详情都可用这个控件排版。
class AvatarItem : public QWidget
{
    Q_OBJECT
public:
    AvatarItem(const QIcon &avatar, const QString &name);

    /// 返回成员头像按钮，详情窗口在其上连接点击操作。
    QPushButton *getAvatar()
    {
        return avatarBtn;
    }

private:
    QPushButton *avatarBtn; ///< 显示本条资料对应的头像。
    QLabel *nameLabel;      ///< 显示本条资料对应的昵称。
};

/////////////////////////////////////////////
/// 表示 "单聊会话详情" 窗口
/////////////////////////////////////////////

/// 展示单聊双方的信息，提供删除好友和从当前聊天选人建群的入口。
class SessionDetailWidget : public QDialog
{
    Q_OBJECT
public:
    SessionDetailWidget(QWidget *parent, const UserInfo &userInfo);

    void clickDeleteFriendBtn();

private:
    QPushButton *deleteFriendBtn; ///< 对当前资料对应的好友提交删除请求。

    UserInfo userInfo; ///< 表示这张资料卡或当前条目对应的人，操作时从中取用户 ID。
};

#endif // SESSIONDETAILWIDGET_H
