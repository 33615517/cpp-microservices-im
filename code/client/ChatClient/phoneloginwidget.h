#ifndef PHONELOGINWIDGET_H
#define PHONELOGINWIDGET_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QTimer>

/// 从账号窗口切换过来的手机登录页。向 DataCenter 申请验证码，并用返回的验证码标识完成登录或注册。
class PhoneLoginWidget : public QWidget
{
    Q_OBJECT
public:
    explicit PhoneLoginWidget(QWidget *parent = nullptr);

    void sendVerifyCode();
    void sendVerifyCodeDone();

    void clickSubmitBtn();
    void phoneLoginDone(bool ok, const QString& reason);
    void phoneRegisterDone(bool ok, const QString& reason);

    void countDown();
    void switchMode();
private:
    QLineEdit* phoneEdit;  ///< 申请短信与提交手机表单时使用的号码输入框。
    QPushButton* sendVerifyCodeBtn;  ///< 触发短信下发，倒计时期间显示等待状态。
    QLineEdit* verifyCodeEdit;  ///< 保存用户手动输入的验证码，提交时读取。
    QLabel* titleLabel;  ///< 随表单模式变化的标题。
    QPushButton* submitBtn;  ///< 提交当前表单，目标接口取决于登录或注册模式。
    QPushButton* switchModeBtn;  ///< 在同一表单的登录与注册状态间切换。

    bool isLoginMode = true;  ///< 决定提交按钮此时发起登录还是注册。
    QString currentPhone = "";    // 记录是使用哪个手机号发送的验证码
    QTimer* timer;  ///< 驱动验证码按钮的倒计时刷新。
    int leftTime = 30;  ///< 距离允许再次获取短信验证码剩余的秒数。

signals:
};

#endif // PHONELOGINWIDGET_H
