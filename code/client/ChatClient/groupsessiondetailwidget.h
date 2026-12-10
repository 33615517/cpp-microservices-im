#ifndef GROUPSESSIONDETAILWIDGET_H
#define GROUPSESSIONDETAILWIDGET_H

#include <QDialog>
#include <QWidget>
#include <QGridLayout>
#include <QLabel>
#include "groupsessiondetailwidget.h"

#include <QVBoxLayout>
#include <QScrollArea>
#include <QScrollBar>
#include <QPushButton>

#include "model/datacenter.h"
#include "sessiondetailwidget.h"
#include "debug.h"
class AvatarItem;

/// 群聊详情对话框。按当前会话 ID 获取成员，再将各人的 AvatarItem 放进网格。
class GroupSessionDetailWidget : public QDialog
{
    Q_OBJECT
public:
    GroupSessionDetailWidget(QWidget* parent);
    void initData();
    void initMembers(const QString& chatSessionId);

    void addMember(AvatarItem* avatarItem);

private:
    QGridLayout* glayout;  ///< 群成员头像按行列排入的网格。
    QLabel* groupNameLabel;  ///< 当前群聊详情的标题。

    // 表示当前要添加的 AvatarItem 处在的行和列
    // 由于整个界面上存在 + 这个按钮, 占据了 (0, 0) 位置. 接下来添加 AvatarItem 就要从
    // (0, 1) 位置添加了
    int curRow = 0;  ///< 下一格成员头像应放的行。
    int curCol = 1;  ///< 下一格成员头像应放的列。
};

#endif
