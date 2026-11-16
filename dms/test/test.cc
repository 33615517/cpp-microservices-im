#include <alibabacloud/Dypnsapi20170525.hpp>
#include <alibabacloud/credentials/Client.hpp>

#include <exception>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace Sms = AlibabaCloud::Dypnsapi20170525;
using Config = AlibabaCloud::OpenApi::Utils::Models::Config;

// 本地可通过 ALIBABA_CLOUD_ACCESS_KEY_ID / ALIBABA_CLOUD_ACCESS_KEY_SECRET 配置。
std::unique_ptr<Sms::Client> createClient() {
    auto credential = std::make_shared<AlibabaCloud::Credentials::Client>();
    Config config;
    config.setCredential(credential);
    config.setEndpoint("dypnsapi.aliyuncs.com");
    config.setProtocol("HTTPS");
    config.setConnectTimeout(5000);
    config.setReadTimeout(10000);
    return std::unique_ptr<Sms::Client>(new Sms::Client(config));
}

int main(int argc, char* argv[]) {
    const bool dryRun = argc == 2 && std::string(argv[1]) == "--dry-run";
    if (argc == 2 && std::string(argv[1]) == "--help") {
        std::cout << "用法：" << argv[0] << " [--dry-run]\n"
                  << "不带参数：使用源码中的参数调用短信发送接口。\n"
                  << "--dry-run：仅打印请求参数，不读取凭证或调用接口。\n";
        return 0;
    }
    if (argc != 1 && !dryRun) {
        std::cerr << "用法：" << argv[0] << " [--dry-run]\n";
        return 2;
    }

    try {
        Sms::Models::SendSmsVerifyCodeRequest request;
        request.setCountryCode("86");
        request.setSchemeName("通信");
        request.setPhoneNumber("17337495113");
        request.setSignName("云渚科技验证平台");
        request.setTemplateCode("100001");
        request.setTemplateParam(R"({"code":"##code##","min":"5"})");
        request.setCodeLength(6);
        request.setValidTime(300);
        request.setInterval(30);
        request.setDuplicatePolicy(1);
        request.setCodeType(1);
        request.setReturnVerifyCode(false);

        // 当前 C++ 请求模型没有 SourceIp 字段；所贴 Java 样例也未设置它。
        if (dryRun) {
            std::cout << request.toMap().dump(2) << '\n';
            return 0;
        }

        auto client = createClient();
        Darabonba::RuntimeOptions runtime;
        runtime.setAutoretry(false);
        const auto response = client->sendSmsVerifyCodeWithOptions(request, runtime);

        // 对应 Java 的 Gson().toJson(resp)，打印完整响应。
        std::cout << response.toMap().dump(2) << '\n';
        if (!response.hasBody()) {
            throw std::runtime_error("接口未返回响应体");
        }
        return response.body().code() == "OK" && response.body().success() ? 0 : 1;
    } catch (const Darabonba::DaraException& error) {
        // 对应 Java 的 TeaException：输出错误信息和诊断地址。
        std::cerr << "Code: " << error.getCode() << '\n'
                  << "Message: " << error.getMessage() << '\n';
        const auto& data = error.getData();
        if (data.is_object() && data.contains("Recommend") && data.at("Recommend").is_string()) {
            std::cerr << "Recommend: " << data.at("Recommend").get<std::string>() << '\n';
        }
    } catch (const std::exception& error) {
        std::cerr << "Message: " << error.what() << '\n';
    }
    return 1;
}
