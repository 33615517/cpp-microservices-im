#ifndef USERINFOWIDGET_H
#define USERINFOWIDGET_H

#include <QLabel>
#include <QPushButton>
#include <QDialog>
#include <QWidget>
#include "model/data.h"

using model::UserInfo;

/// 展示对方资料的窗口。根据好友关系提供发送消息、删除或申请添加等操作。
class UserInfoWidget : public QDialog
{
    Q_OBJECT
public:
    UserInfoWidget(const UserInfo& userInfo, QWidget* parent);
    void initSignalSlot();
    void clickDeleteFriendBtn();
    void clickApplyBtn();

private:
    const UserInfo& userInfo;  ///< 表示这张资料卡或当前条目对应的人，操作时从中取用户 ID。

    QPushButton* avatarBtn;  ///< 显示本条资料对应的头像。
    QLabel* idTag;  ///< 用户 ID 的字段标题。
    QLabel* idLabel;  ///< 当前资料对应的用户 ID。
    QLabel* nameTag;  ///< 昵称字段标题。
    QLabel* nameLabel;  ///< 显示本条资料对应的昵称。
    QLabel* phoneTag;  ///< 手机号字段标题。
    QLabel* phoneLabel;  ///< 资料中展示的手机号码。

    QPushButton* applyBtn;  ///< 为当前用户提交好友申请。
    QPushButton* deleteFriendBtn;  ///< 对当前资料对应的好友提交删除请求。
    QPushButton* sendMessageBtn;  ///< 切换到与此人的单聊会话。
};

#endif // USERINFOWIDGET_H
