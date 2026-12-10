#ifndef NETCLIENT_H
#define NETCLIENT_H

#include <QObject>
#include <QByteArray>
#include <QNetworkAccessManager>
#include <QWebSocket>
#include <QProtobufSerializer>
#include <QNetworkReply>

#include "../model/data.h"

// 此处为了避免 "循环包含" 问题, 就需要使用 前置声明 代替包含头文件
namespace model {
    class DataCenter;

}  // end model

namespace network {

/// DataCenter 持有的网络对象。向网关 POST 序列化后的请求，接收 HTTP 回复及 WebSocket 通知，再更新数据或发出完成信号。
class NetClient : public QObject
{
    Q_OBJECT
private:
    const QString HTTP_URL = qEnvironmentVariable("CHAT_HTTP_URL", QStringLiteral("http://127.0.0.1:9000"));  ///< 拼接各业务 API 的 HTTP 网关地址，实际端口以本常量为准。
    const QString WEBSOCKET_URL = qEnvironmentVariable("CHAT_WEBSOCKET_URL", QStringLiteral("ws://127.0.0.1:9001/ws"));  ///< 用于身份认证和接收通知的长连接地址，独立于 HTTP 地址。
public:
    NetClient(model::DataCenter* dataCenter);


    // 验证网络联通
    void ping();

    // 初始化 websocket
    void initWebsocket();
    // [联调修改]
    void closeWebsocket();

    // 针对 websocket 的处理
    void handleWsResponse(const xingguichutu_im::NotifyMessage& notifyMessage);
    void handleWsMessage(const model::Message& message);
    void handleWsRemoveFriend(const QString& userId);
    void handleWsAddFriendApply(const model::UserInfo& userInfo);
    void handleWsAddFriendProcess(const model::UserInfo& userInfo, bool agree);
    void handleWsSessionCreate(const model::ChatSessionInfo& chatSessionInfo);

    // 发送身份认证请求
    void sendAuth();

    // 生成请求 id
    static QString makeRequestId();

    // 封装发送请求的逻辑
    QNetworkReply* sendHttpRequest(const QString& apiPath, const QByteArray& body);

    // 封装处理响应的逻辑(包括判定 HTTP 正确性, 反序列化, 判定业务上的正确性)
    // 由于不同的 api, 返回的 pb 对象结构, 不同, 为了让一个函数能处理多种不同类型, 需要使用 模板.
    // 通过输出型参数, 表示这次操作是成功还是失败, 以及失败的原因.
    /// T 是本接口的响应类型。返回成功解码的对象，失败原因经 reason 带回，回复对象由 deleteLater 延后释放。
    template <typename T>
    std::shared_ptr<T> handleHttpResponse(QNetworkReply* httpResp, bool* ok, QString* reason) {
        // 1. 判定 HTTP 层面上, 是否出错
        if (httpResp->error() != QNetworkReply::NoError) {
            *ok = false;
            *reason = httpResp->errorString();
            // 这个回复对象仍处在 Qt 的信号回调里，安排回到事件循环后再销毁。
            httpResp->deleteLater();
            return std::shared_ptr<T>();
        }

        // 2. 获取到响应的 body
        QByteArray respBody = httpResp->readAll();

        // 3. 针对 body 反序列化
        std::shared_ptr<T> respObj = std::make_shared<T>();
        respObj->deserialize(&serializer, respBody);

        // 4. 判定业务上的结果是否正确
        if (!respObj->success()) {
            *ok = false;
            *reason = respObj->errmsg();
            httpResp->deleteLater();
            return std::shared_ptr<T>();
        }

        // 5. 释放 httpResp 对象
        httpResp->deleteLater();
        *ok = true;
        return respObj;
    }

    void getMyself(const QString& loginSessionId);
    void getFriendList(const QString& loginSessionId);
    void getChatSessionList(const QString& loginSessionId);
    void getApplyList(const QString& loginSessionId);
    void getRecentMessageList(const QString& loginSessionId, const QString& chatSessionId, bool updateUI);
    void sendMessage(const QString& loginSessionId, const QString& chatSessionId, model::MessageType messageType,
                     const QByteArray& content, const QString& extraInfo);
    void receiveMessage(const QString& chatSessionId);
    void changeNickname(const QString& loginSessionId, const QString& nickname);
    void changeDescription(const QString& loginSessionId, const QString& desc);
    void getVerifyCode(const QString& phone);
    void changePhone(const QString& loginSessionId, const QString& phone, const QString& verifyCodeId, const QString& verifyCode);
    void changeAvatar(const QString& loginSessionId, const QByteArray& avatar);
    void deleteFriend(const QString& loginSessionId, const QString& userId);
    void addFriendApply(const QString& loginSessionId, const QString& userId);
    void acceptFriendApply(const QString& loginSessionId, const QString& userId);
    void rejectFriendApply(const QString& loginSessionId, const QString& userId);
    void createGroupChatSession(const QString& loginSessionId, const QList<QString>& userIdList);
    void getMemberList(const QString& loginSessionId, const QString& chatSessionId);
    void searchUser(const QString& loginSessionId, const QString& searchKey);
    void searchMessage(const QString& loginSessionId, const QString& chatSessionId, const QString& searchKey);
    void searchMessageByTime(const QString& loginSessionId, const QString& chatSessionId, const QDateTime& begTime, const QDateTime& endTime);
    void userLogin(const QString& username, const QString& password);
    void userRegister(const QString& username, const QString& password);
    void phoneLogin(const QString& phone, const QString& verifyCodeId, const QString& verifyCode);
    void phoneRegister(const QString& phone, const QString& verifyCodeId, const QString& verifyCode);
    void getSingleFile(const QString& loginSessionId, const QString& fileId);
    void speechConvertText(const QString& loginSessionId, const QString& fileId, const QByteArray& content);

private:
    model::DataCenter* dataCenter;  ///< 网络回复要更新的数据中心，也是窗口订阅完成信号的对象。

    // http 客户端
    QNetworkAccessManager httpClient;  ///< 管理发往网关的 HTTP 请求，每次请求产生独立的回复对象。

    // websocket 客户端
    QWebSocket websocketClient;  ///< 登录后建立的长连接，接收网关主动发来的二进制通知。

    // 序列化器
    QProtobufSerializer serializer;  ///< 在协议对象和网络字节之间转换，供 HTTP 和 WebSocket 共用。

signals:
};

}  // end network

#endif // NETCLIENT_H
