#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include "verifycodewidget.h"

/// 账号登录和注册共用的窗口。main 创建它，提交时经 DataCenter 发请求，登录成功后显示 MainWidget。
class LoginWidget : public QWidget
{
    Q_OBJECT
public:
    explicit LoginWidget(QWidget *parent = nullptr);

    void switchMode();

    void clickSubmitBtn();
    void userLoginDone(bool ok, const QString& reason);
    void userRegisterDone(bool ok, const QString& reason);

private:
    bool isLoginMode = true;  ///< 决定提交按钮此时发起登录还是注册。

    QLineEdit* usernameEdit;  ///< 账号表单提交时从这里读取用户名。
    QLineEdit* passwordEdit;  ///< 账号表单提交时从这里读取密码。
    QLineEdit* verifyCodeEdit;  ///< 保存用户手动输入的验证码，提交时读取。
    VerifyCodeWidget* verifyCodeWidget;  ///< 显示本轮图形验证码，并负责核对输入字符。

    QLabel* titleLabel;  ///< 随表单模式变化的标题。
    QPushButton* submitBtn;  ///< 提交当前表单，目标接口取决于登录或注册模式。
    QPushButton* phoneModeBtn;  ///< 从账号表单转到手机表单的入口。
    QPushButton* switchModeBtn;  ///< 在同一表单的登录与注册状态间切换。
signals:
};

#endif // LOGINWIDGET_H
