#include"asr.hpp"
#include "etcd.hpp"
#include "logger.hpp"
#include "channel.hpp"
#include <thread>
#include <gflags/gflags.h>
#include "speech.pb.h"
DEFINE_bool(run_mode, false, "程序的运行模式，false-调试； true-发布；");
DEFINE_string(log_file, "", "发布模式下，用于指定日志的输出文件");
DEFINE_int32(log_level, 0, "发布模式下，用于指定日志输出等级");

DEFINE_string(etcd_host, "http://127.0.0.1:2379", "服务注册中心地址");
DEFINE_string(base_service, "/service", "服务监控根目录");
DEFINE_string(speech_service, "/service/speech_service", "服务监控根目录");

int main(int argc, char *argv[])
{
    google::ParseCommandLineFlags(&argc, &argv, true);
    xingguichutu_im::init_logger(FLAGS_run_mode, FLAGS_log_file, FLAGS_log_level);

    // 1. 先构造Rpc信道管理对象
    auto sm = std::make_shared<xingguichutu_im::ServiceManager>();
    sm->declared(FLAGS_speech_service);
    auto put_cb = std::bind(&xingguichutu_im::ServiceManager::onServiceOnline, sm.get(), std::placeholders::_1, std::placeholders::_2);
    auto del_cb = std::bind(&xingguichutu_im::ServiceManager::onServiceOffline, sm.get(), std::placeholders::_1, std::placeholders::_2);

    // 2. 构造服务发现对象
    xingguichutu_im::Discovery::ptr dclient = std::make_shared<xingguichutu_im::Discovery>(
        FLAGS_etcd_host,
        FLAGS_base_service,
        put_cb,
        del_cb);

    // 3. 通过Rpc信道管理对象，获取提供echo服务的信道
    auto channel = sm->choose(FLAGS_speech_service);
    if (!channel)
    {
        return -1;
    }
    //读取语音文件数据
    std::string file_content;
    aip::get_file_content("../test/test.pcm", &file_content) ;

    // 4. 发起EchoRpc调用
    // 2.构造EchoService_Stub对象，用于进行rpc的调用
    xingguichutu_im::SpeechService_Stub stub(channel.get());

    xingguichutu_im::SpeechRecognitionReq request;

    request.set_speech_content(file_content);
    request.set_request_id("11111");
    brpc::Controller *controller = new brpc::Controller();
    xingguichutu_im::SpeechRecognitionRsp *response = new xingguichutu_im::SpeechRecognitionRsp();

    stub.SpeechRecognition(controller, &request, response, nullptr);

    if (controller->Failed())
    {
        std::cout << "调用失败：" << controller->ErrorText() << std::endl;
        return -1;
    }
    if(response->success()==false)
    {
        std::cout<<response->errmsg()<<std::endl;
        return -1;
    }
    std::cout << "服务端响应：" << response->request_id() << std::endl;
    std::cout << "服务端响应：" << response->recognition_result() << std::endl;

    return 0;
}
