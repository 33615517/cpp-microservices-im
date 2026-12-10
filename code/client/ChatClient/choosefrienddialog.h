#ifndef CHOOSEFRIENDDIALOG_H
#define CHOOSEFRIENDDIALOG_H

#include <QDialog>
#include <QWidget>
#include <QHBoxLayout>
#include <QCheckBox>
#include <QLabel>

////////////////////////////////////////////////
/// 选择好友窗口中的一个 元素/好友项
////////////////////////////////////////////////

class ChooseFriendDialog;

/// 建群窗口中的好友条目。复选框记录选人状态，选择变化时同步到所属对话框。
class ChooseFriendItem : public QWidget {
Q_OBJECT
public:
    ChooseFriendItem(ChooseFriendDialog* owner, const QString& userId, const QIcon& avatar, const QString& name, bool checked);

    void paintEvent(QPaintEvent* event) override;
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;

    /// 返回选人条目代表的用户 ID，建群时用它组成成员列表。
    const QString& getUserId() const {
        return userId;
    }

    /// 让选人窗口检查该条目是否勾选。
    QCheckBox* getCheckBox() {
        return checkBox;
    }

private:
    bool isHover = false;  ///< 鼠标进入和离开时更新，供条目绘制悬停效果。

    QCheckBox* checkBox;  ///< 记录此好友是否加入待建群的成员列表。
    QPushButton* avatarBtn;  ///< 显示本条资料对应的头像。
    QLabel* nameLabel;  ///< 显示本条资料对应的昵称。
    ChooseFriendDialog* owner;			// 记录了哪个 QWidget 持有了这个 Item. 此处的 QWidget 应该是一个 ChooseFriendDialog

    QString userId;   					// 记录了当前 Item 对应的 userId 是啥.
};

////////////////////////////////////////////////
/// 选择好友的窗口
////////////////////////////////////////////////

/// 从单聊详情打开的建群窗口。维护候选与已选两列，把选中的用户 ID 提交给 DataCenter。
class ChooseFriendDialog : public QDialog
{
    Q_OBJECT
public:
    ChooseFriendDialog(QWidget* parent, const QString& userId);

    void initLeft(QHBoxLayout* layout);
    void initRight(QHBoxLayout* layout);
    void clickOkBtn();
    QList<QString> generateMemberList();

    void initData();

    void addFriend(const QString& userId, const QIcon& avatar, const QString& name, bool checked);
    void addSelectedFriend(const QString& userId, const QIcon& avatar, const QString& name);
    void deleteSelectedFriend(const QString& userId);


private:
    // 保存左侧全部好友列表的 QWidget
    QWidget* totalContainer;  ///< 左侧可供选择的好友条目容器。
    // 保存右侧选中好友列表的 QWidget
    QWidget* selectedContainer;  ///< 右侧已经选为群成员的条目容器。

    // 当前选择窗口是点击哪个用户来弹出的.
    QString userId;  ///< 当前操作对应的用户标识，供选择成员或处理好友关系使用。
};

#endif // CHOOSEFRIENDDIALOG_H
