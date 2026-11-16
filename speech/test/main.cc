#include <cstdlib>
#include "../aip-cpp-sdk-4.16.7/speech.h"

void asr(aip::Speech &client)
{
    // 无可选参数调用接口
    std::string file_content;
    aip::get_file_content("test.pcm", &file_content);
    Json::Value result = client.recognize(file_content, "pcm", 16000, aip::null);

    // 极速版调用函数
    // Json::Value result = client.recognize_pro(file_content, "pcm", 16000, aip::null);

    if(result["err_no"].asInt()!=0)
    {
        std::cout<<result["err_msg"].asString()<<std::endl;
        return;
    }
    std::cout<<result["result"][0].asString()<<std::endl;
}
int main()
{
    // 设置APPID/AK/SK
    std::string app_id = std::getenv("BAIDU_APP_ID") ? std::getenv("BAIDU_APP_ID") : "";
    std::string api_key = std::getenv("BAIDU_API_KEY") ? std::getenv("BAIDU_API_KEY") : "";
    std::string secret_key = std::getenv("BAIDU_SECRET_KEY") ? std::getenv("BAIDU_SECRET_KEY") : "";

    aip::Speech client(app_id, api_key, secret_key);
    asr(client);
    return 0;
}