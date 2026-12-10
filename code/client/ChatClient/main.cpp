#include "mainwidget.h"

#include <QApplication>

#include "model/data.h"
#include "debug.h"

#include "loginwidget.h"

#include "model/datacenter.h"

FILE* output = nullptr;

/// 部署开关启用时接管 Qt 日志，把消息写入已打开的日志文件并刷新。
void msgHandler(QtMsgType type, const QMessageLogContext& context, const QString& msg)
{
    (void) type;
    (void) context;
    const QByteArray& log = msg.toUtf8();
    fprintf(output, "%s\n", log.constData());
    fflush(output);		// 确保数据落入硬盘
}

/// 创建 QApplication 并显示初始窗口，最后进入事件循环，让按钮和网络回复都能触发回调。
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

#if DEPOLY
    output = fopen("./log.txt", "a");
    qInstallMessageHandler(msgHandler);
#endif

#if TEST_SKIP_LOGIN
    MainWidget* w = MainWidget::getInstance();
    w->show();
#else
    LoginWidget* loginWidget = new LoginWidget(nullptr);
    loginWidget->show();
#endif

#if TEST_NETWORK
    // network::NetClient netClient(nullptr);
    // netClient.ping();

    model::DataCenter* dataCenter = model::DataCenter::getInstance();
    dataCenter->ping();
#endif
    return a.exec();
}
