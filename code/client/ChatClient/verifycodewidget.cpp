#include "verifycodewidget.h"

#include <QPainter>

#include "model/data.h"

/// 初始化随机数发生器和验证码，使登录窗口第一次显示时即可核对输入。
VerifyCodeWidget::VerifyCodeWidget(QWidget *parent) : QWidget(parent), randomGenerator(model::getTime())
{
    verifyCode = generateVerifyCode();
}

// 下列代码, 生成的是 "随机的大写字母", 类似的思路, 也可以生成小写字母和阿拉伯数字
// 如果代码中, 同时混着存在大小写字母和阿拉伯数字的话, 可能存在一个问题:
// 有些字符, 会混淆. 比如 O o 0; 再比如 I 1 l;
/// 随机产生本轮图形验证码字符并返回给控件。
QString VerifyCodeWidget::generateVerifyCode()
{
    QString code;
    for (int i = 0; i < 4; ++i) {
        // 每次循环生成一个字符.
        int init = 'A';
        init += randomGenerator.generate() % 26;
        code += static_cast<QChar>(init);
    }
    return code;
}

/// 更换当前验证码并请求重绘，随后校验使用这次生成的值。
void VerifyCodeWidget::refreshVerifyCode()
{
    verifyCode = generateVerifyCode();
    // 通过 update 就可以起到 "刷新界面" , 本身就是触发 paintEvent
    this->update();
}

/// 比对表单输入和控件当前的验证码，布尔结果决定是否继续提交。
bool VerifyCodeWidget::checkVerifyCode(const QString &verifyCode)
{
    // 此处比较验证码的时候, 需要忽略大小写.
    return this->verifyCode.compare(verifyCode, Qt::CaseInsensitive) == 0;
}

/// Qt 要求重绘控件时执行，根据当前内容或选中状态绘制可见区域。
void VerifyCodeWidget::paintEvent(QPaintEvent *event)
{
    (void) event;
    const int width = 180;
    const int height = 80;

    QPainter painter(this);
    QPen pen;
    QFont font("楷体",25,QFont::Bold,true);
    painter.setFont(font);

    // 画点: 添加随机噪点
    for(int i = 0; i < 100; i++)
    {
        pen = QPen(QColor(randomGenerator.generate() % 256, randomGenerator.generate() % 256, randomGenerator.generate() % 256));
        painter.setPen(pen);
        painter.drawPoint(randomGenerator.generate() % width, randomGenerator.generate() % height);
    }

    // 画线: 添加随机干扰线
    for(int i = 0; i < 5; i++)
    {
        pen = QPen(QColor(randomGenerator.generate() % 256, randomGenerator.generate() % 256, randomGenerator.generate() % 256));
        painter.setPen(pen);
        painter.drawLine(randomGenerator.generate() % width, randomGenerator.generate() % height,
                         randomGenerator.generate() % width, randomGenerator.generate() % height);
    }

    // 绘制验证码
    for(int i = 0; i < verifyCode.size(); i++)
    {
        pen = QPen(QColor(randomGenerator.generate() % 255, randomGenerator.generate() % 255, randomGenerator.generate() % 255));
        painter.setPen(pen);
        painter.drawText(5+20*i, randomGenerator.generate() % 10, 30, 30, Qt::AlignCenter, QString(verifyCode[i]));
    }
}

/// 点击验证码图时刷新字符并重绘，让用户可以换一张图。
void VerifyCodeWidget::mousePressEvent(QMouseEvent *event)
{
    (void) event;
    this->refreshVerifyCode();
}
