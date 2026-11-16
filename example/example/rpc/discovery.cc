#include "../common/etcd.hpp"
#include "../common/logger.hpp"
#include "../common/channel.hpp"
#include <thread>
#include <gflags/gflags.h>
#include <main.pb.h>
DEFINE_bool(run_mode, false, "程序的运行模式，false-调试； true-发布；");
DEFINE_string(log_file, "", "发布模式下，用于指定日志的输出文件");
DEFINE_int32(log_level, 0, "发布模式下，用于指定日志输出等级");

DEFINE_string(etcd_host, "http://127.0.0.1:2379", "服务注册中心地址");
DEFINE_string(base_service, "/service", "服务监控根目录");
DEFINE_string(call_service, "/service/echo", "服务监控根目录");

int main(int argc, char *argv[])
{
    google::ParseCommandLineFlags(&argc, &argv, true);
    xingguichutu_im::init_logger(FLAGS_run_mode, FLAGS_log_file, FLAGS_log_level);

    // 1. 先构造Rpc信道管理对象
    auto sm = std::make_shared<xingguichutu_im::ServiceManager>();
    sm->declared(FLAGS_call_service);
    auto put_cb = std::bind(&xingguichutu_im::ServiceManager::onServiceOnline, sm.get(), std::placeholders::_1, std::placeholders::_2);
    auto del_cb = std::bind(&xingguichutu_im::ServiceManager::onServiceOffline, sm.get(), std::placeholders::_1, std::placeholders::_2);

    // 2. 构造服务发现对象
    xingguichutu_im::Discovery::ptr dclient = std::make_shared<xingguichutu_im::Discovery>(
        FLAGS_etcd_host,
        FLAGS_base_service,
        put_cb,
        del_cb);

    // 3. 通过Rpc信道管理对象，获取提供echo服务的信道
    auto channel = sm->choose(FLAGS_call_service);
    if (!channel)
    {
        return -1;
    }
    // 4. 发起EchoRpc调用
    // 2.构造EchoService_Stub对象，用于进行rpc的调用
    example::EchoService_Stub stub(channel.get());

    example::EchoRequest request;
    example::EchoResponse response;
    brpc::Controller controller;

    request.set_message("你好");
    stub.Echo(&controller, &request, &response, nullptr);

    if (controller.Failed())
    {
        std::cout << "调用失败：" << controller.ErrorText() << std::endl;
        return -1;
    }

    std::cout << "服务端响应：" << response.message() << std::endl;

    std::this_thread::sleep_for(std::chrono::seconds(600));

    return 0;
}
