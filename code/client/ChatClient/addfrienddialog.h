#ifndef ADDFRIENDDIALOG_H
#define ADDFRIENDDIALOG_H

#include <QDialog>
#include <QGridLayout>
#include <QLineEdit>

#include "model/data.h"
#include <winsock.h>

#include <QGridLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QScrollArea>
#include <QScrollBar>
#include "model/datacenter.h"

#include "debug.h"
using model::UserInfo;
using namespace model;
//////////////////////////////////////
/// 表示一个好友搜索的结果
//////////////////////////////////////
/// 搜索结果里的一位用户。点击添加按钮时将对方 ID 交给 DataCenter 发好友申请。
class FriendResultItem : public QWidget
{
    Q_OBJECT
public:
    FriendResultItem(const UserInfo &userInfo);
    void clickAddBtn();

private:
    const UserInfo &userInfo; ///< 表示这张资料卡或当前条目对应的人，操作时从中取用户 ID。

    QPushButton *addBtn; ///< 对这一行的用户发好友申请，点击后更新按钮状态。
};

//////////////////////////////////////
/// 整个搜索好友的窗口
//////////////////////////////////////
/// 主窗口打开的用户搜索对话框。向 DataCenter 提交关键词，再把结果显示为 FriendResultItem。
class AddFriendDialog : public QDialog
{
    Q_OBJECT
public:
    AddFriendDialog(QWidget *parent);

    // 初始化结果显示区
    void initResultArea();

    // 往窗口中新增一个好友搜索结果
    void addResult(const UserInfo &userInfo);

    // 清空界面上所有的好友结果
    void clear();

    void setSearchKey(const QString &searchKey);

    void clickSearchBtn();
    void clickSearchBtnDone();

private:
    QLineEdit *searchEdit; ///< 用户输入的查询文字，查询动作从这里取关键词。

    // 整个窗口总的网格布局
    QGridLayout *layout; ///< 控制当前窗口的控件位置，添加或切换内容时使用。

    // 保存搜索好友的结果
    QWidget *resultContainer; ///< 搜索完成后在这个区域插入用户结果行。
};

#endif // ADDFRIENDDIALOG_H
