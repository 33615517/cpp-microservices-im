#ifndef VERIFYCODEWIDGET_H
#define VERIFYCODEWIDGET_H

#include <QWidget>
#include <QRandomGenerator>

/// 嵌入账号表单的图形验证码控件。自己生成、绘制字符，由 LoginWidget 在提交前核对输入。
class VerifyCodeWidget : public QWidget
{
    Q_OBJECT
public:
    explicit VerifyCodeWidget(QWidget *parent = nullptr);

    // 通过这个函数, 生成随机的验证码字符串
    QString generateVerifyCode();

    // 重新生成验证码并显示到界面上
    void refreshVerifyCode();

    // 检验验证码是否匹配
    bool checkVerifyCode(const QString& verifyCode);

    void paintEvent(QPaintEvent* event) override;

    // 用户点击的时候, 刷新验证码, 并重新显示.
    void mousePressEvent(QMouseEvent* event) override;

private:
    // 随机数生成器
    QRandomGenerator randomGenerator;  ///< 生成图形验证码及绘制时使用的随机值。

    // 保存验证码的值
    QString verifyCode = "";  ///< 本轮控件绘制并用于比对输入的字符。

signals:
};

#endif // VERIFYCODEWIDGET_H
