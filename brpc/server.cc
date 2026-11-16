#include <brpc/server.h>
#include <brpc/closure_guard.h>
#include <butil/logging.h>
#include <iostream>
#include "main.pb.h"
// 1.继承 main.proto 生成的服务接口，重写 Echo 实现业务逻辑。
class EchoServiceImpl : public example::EchoService
{
public:
    EchoServiceImpl() {}
    ~EchoServiceImpl() {}
    // request 保存客户端参数，response 用于填写返回数据。
    virtual void Echo(google::protobuf::RpcController *controller,
                      const ::example::EchoRequest *request,
                      ::example::EchoResponse *response,
                      ::google::protobuf::Closure *done) override
    {
        // 离开作用域时自动调用 done->Run()，通知 brpc 发送响应。
        brpc::ClosureGuard rpc_guard(done);
        std::cout << "收到消息：" << request->message() << std::endl;

        std::string str = request->message() + "--这是响应！！";
        response->set_message(str);
    }

private:
};

int main(int argc, char *argv[])
{
    // 1.关闭brpc的默认日志输出
    logging::LoggingSettings settings;
    settings.logging_dest = logging::LoggingDestination::LOG_TO_NONE;
    logging::InitLogging(settings);
    // 2.构造服务器对象
    brpc::Server server;
    // 3.向服务器对象中，新增EchoService服务
    EchoServiceImpl echo_service;
    //SERVER_DOESNT_OWN_SERVICE : Server 不负责释放服务对象
    //SERVER_OWNS_SERVICE	    : Server 负责释放服务对象
    int ret = server.AddService(&echo_service, brpc::ServiceOwnership::SERVER_DOESNT_OWN_SERVICE);
    if (ret == -1)
    {
        std::cout << "添加rpc服务失败!\n";
        return -1;
    }
    // 4.启动服务器
    brpc::ServerOptions options;
    options.idle_timeout_sec = -1; //-1 表示不因连接空闲而主动断开
    options.num_threads = 1;       // 工作线程数的建议值，实际数量由框架统一管理
    ret = server.Start(8080, &options);
    if (ret == -1)
    {
        std::cout << "启动服务失败\n";
        return -1;
    }
    // 阻塞等待退出信号（如 Ctrl+C），随后停止服务并等待工作结束。
    server.RunUntilAskedToQuit();

    return 0;
}
