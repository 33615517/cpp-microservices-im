
#pragma once

#include <alibabacloud/Dypnsapi20170525.hpp>

#include <cstdlib>
#include <iostream>
#include <string>
#include <memory>
#include <stdexcept>

namespace xingguichutu_im
{

    class DMSClient
    {
    public:
        using ptr = std::shared_ptr<DMSClient>;

        DMSClient(const std::string &accessKeyId,
                  const std::string &accessKeySecret)
            : _config(makeConfig(accessKeyId, accessKeySecret)),
              _client(_config) {}
        // 发送短信验证码
        bool sendCode(const std::string &phone)
        {
            try
            {
                AlibabaCloud::Dypnsapi20170525::Models::SendSmsVerifyCodeRequest request;

                request.setPhoneNumber(phone);
                request.setCountryCode("86");
                request.setSchemeName("通信");
                request.setSignName("云渚科技验证平台");
                request.setTemplateCode("100001");

                // 根据实际短信模板变量修改
                request.setTemplateParam(
                    R"({"code":"##code##","min":"5"})");

                request.setCodeType(1);
                request.setCodeLength(6);
                request.setValidTime(300);
                request.setInterval(30);
                request.setDuplicatePolicy(1);
                request.setReturnVerifyCode(false);

                // 当前 SDK 没有 SourceIp setter，通过扩展查询参数传入。
                Darabonba::ExtendsParameters extends;
                extends.setQueries({{"SourceIp", "117.159.10.46"}});
                auto runtime = makeRuntime();
                runtime.setExtendsParameters(extends);

                auto response = _client.sendSmsVerifyCodeWithOptions(
                    request, runtime);

                if (!response.hasBody())
                {
                    std::cerr << "短信发送失败：响应体为空！\n";
                    return false;
                }

                const auto &body = response.body();

                if (body.code() != "OK" || !body.success())
                {
                    std::cerr << "短信发送失败："
                              << body.message() << std::endl;
                    return false;
                }

                std::cout << "验证码发送成功！" << std::endl;
                return true;
            }
            catch (const std::exception &e)
            {
                std::cerr << "短信发送异常：" << e.what() << std::endl;
                return false;
            }
        }

        // 核验短信验证码
        bool verifyCode(const std::string &phone,
                        const std::string &code)
        {
            try
            {
                AlibabaCloud::Dypnsapi20170525::Models::CheckSmsVerifyCodeRequest request;

                request.setPhoneNumber(phone);
                request.setCountryCode("86");
                request.setVerifyCode(code);

                request.setSchemeName("通信");

                auto response = _client.checkSmsVerifyCodeWithOptions(
                    request, makeRuntime());

                if (!response.hasBody())
                {
                    std::cerr << "验证码核验失败：响应体为空！\n";
                    return false;
                }

                const auto &body = response.body();

                if (body.code() != "OK" || !body.success())
                {
                    std::cerr << "核验接口调用失败："
                              << body.message() << std::endl;
                    return false;
                }

                if (!body.hasModel() ||
                    body.model().verifyResult() != "PASS")
                {
                    std::cerr << "验证码错误或已失效！" << std::endl;
                    return false;
                }

                std::cout << "验证码核验成功！" << std::endl;
                return true;
            }
            catch (const std::exception &e)
            {
                std::cerr << "验证码核验异常：" << e.what() << std::endl;
                return false;
            }
        }

    private:
        // 获取环境变量
        static std::string getEnv(const char *name)
        {
            const char *value = std::getenv(name);
            return value == nullptr ? "" : value;
        }

        // 获取必需的环境变量
        static std::string requiredEnv(const char *name)
        {
            std::string value = getEnv(name);
            if (value.empty())
                throw std::runtime_error(
                    std::string("缺少环境变量：") + name);

            return value;
        }

        // 初始化阿里云 SDK 配置
        static AlibabaCloud::OpenApi::Utils::Models::Config
        makeConfig(const std::string &accessKeyId,
                   const std::string &accessKeySecret)
        {
            if (accessKeyId.empty() || accessKeySecret.empty())
                throw std::runtime_error("阿里云短信密钥不能为空");

            AlibabaCloud::OpenApi::Utils::Models::Config config;

            config.setAccessKeyId(accessKeyId);
            config.setAccessKeySecret(accessKeySecret);

            config.setEndpoint("dypnsapi.aliyuncs.com");
            config.setProtocol("HTTPS");
            config.setRegionId("cn-hangzhou");
            config.setConnectTimeout(5000);
            config.setReadTimeout(10000);

            return config;
        }

        // SDK 请求运行配置
        static Darabonba::RuntimeOptions makeRuntime()
        {
            Darabonba::RuntimeOptions runtime;
            runtime.setAutoretry(false);
            return runtime;
        }

    private:
        AlibabaCloud::OpenApi::Utils::Models::Config _config;
        AlibabaCloud::Dypnsapi20170525::Client _client;
    };

} // namespace xingguichutu_im
