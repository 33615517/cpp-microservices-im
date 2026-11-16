#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/async.h>
#include <iostream>
int main()
{
    // 设置全局的刷新策略
    // 每秒刷新
    spdlog::flush_every(std::chrono::seconds(1));
    // 遇到debug以上等级的日志立即刷新
    spdlog::flush_on(spdlog::level::level_enum::debug);
    // 设置全局的日志输出等级 -- 无所谓 --每个日志器可以独立进行设置
    spdlog::set_level(spdlog::level::level_enum::debug);
    // 创建同步日志器（标准输出/文件）--默认同步日志器
    auto logger = spdlog::stdout_color_mt<spdlog::async_factory>("default-logger");
    //auto logger = spdlog::basic_logger_mt("file-logger","./sync.log");
    // 设置日志器的刷新策略，以及设置日志器的输出等级
    // logger->flush_on(spdlog::level::level_enum::debug);;
    // logger->set_level(spdlog::level::level_enum::debug);
    // 设置日志输出格式
    logger->set_pattern("[%n][%H:%M:%S] [%t] [%-8l - %v] ");
    // 进行简单的日志输出
    logger->trace("你好！{}", "lty");
    logger->debug("你好！{}", "lty");
    logger->info("你好！{}", "lty");
    logger->warn("你好！{}", "lty");
    logger->error("你好！{}", "lty");
    logger->critical("你好！{}", "lty");
    std::cout << "完";
    return 0;
}