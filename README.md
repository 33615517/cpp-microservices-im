# cpp-microservices-im
A C++-based instant messaging system built with a microservices architecture.

项目仍在开发中，目前保留各组件练习、公共封装和组合示例的原始目录结构。
各目录使用自己的 Makefile 或 CMakeLists.txt，暂未提供统一构建入口；部分示例仍需后续完善。

## 本地配置

源码中的凭证改为从环境变量读取，已有的 gflags 命令行参数仍可覆盖默认值。
请在运行相应示例前配置自己的凭证：

| 示例 | 环境变量 |
| --- | --- |
| 百度语音识别 | `BAIDU_APP_ID`、`BAIDU_API_KEY`、`BAIDU_SECRET_KEY` |
| `example/rabbitMQ` | `RABBITMQ_PASSWORD`，用户名和地址使用原有 `--user`、`--host` 参数 |
| `mq/test` | `AMQP_URL`，未设置时使用本地 RabbitMQ 的默认 guest 账户 |
| ODB / MySQL | `MYSQL_PASSWORD`，其他连接信息使用原有命令行参数 |
| 阿里云短信 | `ALIBABA_CLOUD_ACCESS_KEY_ID`、`ALIBABA_CLOUD_ACCESS_KEY_SECRET`，可选 `ALIBABA_CLOUD_SECURITY_TOKEN` |

构建目录、可执行文件和日志保留在本地，由 `.gitignore` 排除。

## 第三方源码

SDK 保留在原有目录中，随项目直接跟踪源码；上游许可证保留在对应目录。

- `etcd/etcd-cpp-apiv3`：基于上游提交 `7c6e714f188f9576e25e0350cac4181139eec23e`。
- `dms/dypnsapi-20170525`：基于上游提交 `e215134ec4e1662de60b3054bc41450ff2b97fb1`，包含当前已有的本地修改。
- `common/aip-cpp-sdk-4.16.7`：百度 AI C++ SDK 4.16.7。
