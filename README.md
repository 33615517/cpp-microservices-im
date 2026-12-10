# cpp-microservices-im
A C++-based instant messaging system built with a microservices architecture.

## 即时通讯项目

- `code/server` 包含网关、用户、好友、文件、语音识别、消息转发和消息存储服务。
- `code/client/ChatClient` 是 Qt 6 桌面客户端。HTTP 请求和 WebSocket 通知使用 Protobuf。
- `example` 保留各组件的独立示例。

### 构建 Qt 客户端

在 `code/client/ChatClient` 目录使用 Qt 6.7.3、MSVC 和 vcpkg 安装的 Protobuf。把下面的路径换成实际安装目录。

```powershell
cmake --preset qt-msvc -DCMAKE_PREFIX_PATH='C:/Qt/6.7.3/msvc2022_64;C:/vcpkg/installed/x64-windows'
cmake --build --preset qt-msvc-debug
```

客户端默认使用本机的 HTTP 9000 和 WebSocket 9001 端口。连接其他网关时，在启动进程前设置 `CHAT_HTTP_URL` 和 `CHAT_WEBSOCKET_URL`，WebSocket 地址包含 `/ws`。

### 配置 Docker 服务端

在 `code/server` 目录将 `.env.example` 复制为 `.env`，设置 MySQL 和 RabbitMQ 的密码。把 `conf/*.conf.example` 复制为对应的 `.conf`，填入各服务的 `mysql_pswd`、`mq_pswd` 以及使用的语音识别和短信凭证。MySQL、RabbitMQ 服务与应用连接配置应使用相同的密码。

Compose 的服务镜像使用各模块 `build/` 下的 Linux 可执行文件。先在装有 CMake、Protobuf、ODB 和相应库的 Linux 环境中构建各模块，如 `cmake -S file -B file/build` 和 `cmake --build file/build`。七个模块构建完成后执行 `bash depends.sh`，再执行 `docker compose up -d --build`。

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
