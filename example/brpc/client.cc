#include <brpc/channel.h>
#include <brpc/controller.h>
#include <google/protobuf/stubs/callback.h>
#include <iostream>

#include "main.pb.h"

// 仅供下方异步示例使用：调用完成后，在回调中检查结果并释放对象。
void callback(brpc::Controller *cntl1, example::EchoResponse *response)
{
    std::unique_ptr<brpc::Controller> cntl(cntl1);
    std::unique_ptr<example::EchoResponse> response(response);
    if (cntl->Failed())
        std::cout << "调用失败：" << cntl->ErrorText() << std::endl;
    else
        std::cout << "收到响应：" << response->message() << std::endl;

}

int main(int argc, char *argv[])
{
    // 1.构造Channel信道，连接服务器
    brpc::ChannelOptions options;
    options.connect_timeout_ms = -1; // 连接等待超时时间，-1一直等待
    options.timeout_ms = -1;         // RPC请求等待超时时间，-1一直等待
    options.max_retry = 3;           // 请求重试次数
    options.protocol = "baidu_std";  // 序列化协议,默认使用baidu_std
    brpc::Channel channel;
    int ret = channel.Init("127.0.0.1:8080", &options);
    if (ret == -1)
    {
        std::cout << "初始化信道失败!\n";
        return -1;
    }
    // 2.构造EchoService_Stub对象，用于进行rpc的调用
    example::EchoService_Stub stub(&channel);
    // 3.同步调用：传入 nullptr，Echo 返回时本次调用已经结束。
    // 调用期间不会离开当前作用域，所以可以直接使用栈对象。
    // {
    //     example::EchoRequest request;
    //     example::EchoResponse response;
    //     brpc::Controller controller;

    //     request.set_message("你好");
    //     stub.Echo(&controller, &request, &response, nullptr);

    //     if (controller.Failed())
    //     {
    //         std::cout << "调用失败：" << controller.ErrorText() << std::endl;
    //         return -1;
    //     }

    //     std::cout << "服务端响应：" << response.message() << std::endl;
    // }

    
    // 4.异步调用示例：单独练习时，注释上面的同步部分并取消本段注释。
    // 关键是对象要存活到使用结束；这里用 new 演示由回调管理对象。
    {
        auto *request = new example::EchoRequest;
        auto *response = new example::EchoResponse;
        auto *controller = new brpc::Controller;

        request->set_message("你好（异步）");
        auto *closure = google::protobuf::NewCallback(
            callback, controller, response);

        // 必须提前保存 ID，回调可能很快执行并删除 controller。
        const auto call_id = controller->call_id();
        stub.Echo(controller, request, response, closure);

        // 传入回调后，不必在 Echo 中等待响应，这里可以继续处理其他事情。
        // 此后不要再访问 controller 和 response，它们可能已被回调删除。
        std::cout << "异步调用已发起，可以先处理其他事情" << std::endl;

        // 示例即将退出，先等待本次调用及回调完成，防止进程提前结束。
        brpc::Join(call_id);
        delete request; // request 由主函数释放，controller 和 response 由回调释放。
        // NewCallback 创建的 closure 执行后会自行释放，不要再手动 delete。
    }
    

    return 0;
}
