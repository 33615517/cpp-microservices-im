#include <cstdlib>
#include "../../common/asr.hpp"
#include "gflags/gflags.h"
DEFINE_string(app_id, (std::getenv("BAIDU_APP_ID") ? std::getenv("BAIDU_APP_ID") : ""), "语言平台应用ID");
DEFINE_string(api_key, (std::getenv("BAIDU_API_KEY") ? std::getenv("BAIDU_API_KEY") : ""), "语音平台api密钥");
DEFINE_string(scret_key, (std::getenv("BAIDU_SECRET_KEY") ? std::getenv("BAIDU_SECRET_KEY") : ""), "语音平台加密密钥ID");

DEFINE_bool(run_mode, false, "程序的运行模式，false-调试； true-发布；");
DEFINE_string(log_file, "", "发布模式下，用于指定日志的输出文件");
DEFINE_int32(log_level, 0, "发布模式下，用于指定日志输出等级");

int main(int argc, char *argv[])
{
    google::ParseCommandLineFlags(&argc, &argv, true);
    xingguichutu_im::init_logger(FLAGS_run_mode, FLAGS_log_file, FLAGS_log_level);
    xingguichutu_im::ASRClient client(FLAGS_app_id, FLAGS_api_key, FLAGS_scret_key);
    std::string file_content;
    if (aip::get_file_content("test.pcm", &file_content) != 0)
    {
        LOG_ERROR("读取 test.pcm 失败，请在 example/asr 目录运行程序");
        return -1;
    }
    std::string res = client.recognize(file_content);
    if (res.empty())
    {
        return -1;
    }
    std::cout << res << std::endl;
    return 0;
}
