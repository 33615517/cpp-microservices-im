#pragma once

#include "aip-cpp-sdk-4.16.7/speech.h"
#include "logger.hpp"

namespace xingguichutu_im
{

    class ASRClient
    {
    public:
        using ptr = std::shared_ptr<ASRClient>;
        ASRClient(const std::string &app_id,
                  const std::string &api_key,
                  const std::string &secret_key) : _client(app_id, api_key, secret_key)
        {
        }
        std::string recognize(const std::string &speech_data,std::string &err)
        {
            if (speech_data.empty())
            {
                LOG_ERROR("语音识别失败：音频数据为空");
                err = "语音识别失败：音频数据为空";
                return std::string("");
            }

            Json::Value result = _client.recognize(speech_data, "pcm", 16000, aip::null);

            // 极速版调用函数
            // Json::Value result = client.recognize_pro(speech_data, "pcm", 16000, aip::null);

            if (!result.isObject() || !result.isMember("err_no") ||
                result["err_no"].asInt() != 0)
            {
                LOG_ERROR("语音识别失败：{}", result.toStyledString());
                err = result["err_msg"].asString();
                return std::string("");
            }

            if (!result["result"].isArray() || result["result"].empty() ||
                !result["result"][0].isString())
            {
                LOG_ERROR("语音识别失败：返回结果为空或格式错误");
                err = result["err_msg"].asString();
                return std::string("");
            }
            return result["result"][0].asString();
        }

    private:
        aip::Speech _client;
    };

} // namespace xingguichutu_im
