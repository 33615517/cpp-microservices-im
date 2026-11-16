#include "../common/etcd.hpp"
#include "../common/logger.hpp"
#include "main.pb.h"
#include <brpc/server.h>
#include <brpc/closure_guard.h>
#include <butil/logging.h>
#include <iostream>
#include <thread>
#include <gflags/gflags.h>
DEFINE_bool(run_mode, false, "程序的运行模式，false-调试； true-发布；");
DEFINE_string(log_file, "", "发布模式下，用于指定日志的输出文件");
DEFINE_int32(log_level, 0, "发布模式下，用于指定日志输出等级");

DEFINE_string(etcd_host, "http://127.0.0.1:2379", "服务注册中心地址");
DEFINE_string(base_service, "/service", "服务监控根目录");
DEFINE_string(instance_name, "/echo/instance", "当前实例名称");
DEFINE_string(access_host, "127.0.0.1:7070", "当前实例的外部访问地址");
DEFINE_int32(listen_port, 7070, "Rpc服务器监听端口");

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

    google::ParseCommandLineFlags(&argc, &argv, true);
    xingguichutu_im::init_logger(FLAGS_run_mode, FLAGS_log_file, FLAGS_log_level);
    // 服务端改造思路：
    // 1. 构造Echo服务；
    //   2. 搭建Rpc服务器；
    //    3. 运行Rpc服务

    // 1.关闭brpc的默认日志输出
    logging::LoggingSettings settings;
    settings.logging_dest = logging::LoggingDestination::LOG_TO_NONE;
    logging::InitLogging(settings);
    // 2.构造服务器对象
    brpc::Server server;
    // 3.向服务器对象中，新增EchoService服务
    EchoServiceImpl echo_service;
    // SERVER_DOESNT_OWN_SERVICE : Server 不负责释放服务对象
    // SERVER_OWNS_SERVICE	    : Server 负责释放服务对象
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
    ret = server.Start(FLAGS_listen_port, &options);
    if (ret == -1)
    {
        std::cout << "启动服务失败\n";
        return -1;
    }

    //     4. 注册服务；
    xingguichutu_im::Registry::ptr rclient = std::make_shared<xingguichutu_im::Registry>(FLAGS_etcd_host);
    rclient->registry(
        FLAGS_base_service + FLAGS_instance_name,
        FLAGS_access_host);

    // 阻塞等待退出信号（如 Ctrl+C），随后停止服务并等待工作结束。
    server.RunUntilAskedToQuit();

    return 0;
}
