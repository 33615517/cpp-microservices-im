#ifndef DATACENTER_H
#define DATACENTER_H

#include <QWidget>
#include "data.h"

#include "../network/netclient.h"

namespace model
{

    /// 各窗口共享的客户端数据。保存登录凭据和按会话组织的消息，持有 NetClient，窗口可订阅它的业务完成信号。
    class DataCenter : public QObject
    {
        Q_OBJECT

    public:
        static DataCenter *getInstance();
        ~DataCenter();

    private:
        DataCenter();

        QString dataFilePath() const;//对于每个不同的userID创建不同的目录，避免不同多个客户端在同一用户运行，会相互覆盖对应的json文件



        static DataCenter *instance; ///< 各窗口通过 getInstance 取得的共享对象。

        // 列出 DataCenter 中要组织管理的所有的数据

        // 当前客户端登录到服务器对应的登录会话 id
        QString loginSessionId = ""; ///< 网关返回的登录凭据，后续请求填入 session_id，长连接也用它认领身份。

        // 当前的用户信息
        UserInfo *myself = nullptr; ///< 网关返回的本人资料，供头像显示及构造自己发出的消息使用。

        // 好友列表
        QList<UserInfo> *friendList = nullptr; ///< 好友页共用的数据，尚未加载时窗口可发起请求。

        // 会话列表
        QList<ChatSessionInfo> *chatSessionList = nullptr; ///< 中间列表使用的聊天记录索引，顺序决定会话条目的排列。
        // 记录当前选中的会话是哪个~~
        QString currentChatSessionId = ""; ///< 当前消息区显示的聊天，决定发送目标及来信是否计为未读。
        // 记录每个会话中, 都有哪些成员(主要针对群聊). key 为 chatSessionId, value 为成员列表
        QHash<QString, QList<UserInfo>> *memberList = nullptr; ///< 聊天 ID 到成员列表的映射，群详情按 ID 取出对应的一组人。

        // 待处理的好友申请列表
        QList<UserInfo> *applyList = nullptr; ///< 等待本人处理的好友申请，接受或拒绝后更新这个列表。

        // 每个会话的最近消息列表, key 为 chatSessionId, value 为消息列表
        QHash<QString, QList<Message>> *recentMessages = nullptr; ///< 聊天 ID 到最近消息的映射，切换会话时可复用已取到的记录。

        // 存储每个会话, 未读消息的个数. key 为 chatSessionId, value 为未读消息的个数.
        QHash<QString, int> *unreadMessageCount = nullptr; ///< 每个聊天各自的未读数，切回该聊天时清零并保存。

        // 用户的好友搜索结果.
        QList<UserInfo> *searchUserResult = nullptr; ///< 最近一次搜索用户得到的资料，供添加好友对话框取用。

        // 历史消息搜索结果.
        QList<Message> *searchMessageResult = nullptr; ///< 最近一次关键词或时间检索的结果，供历史窗口逐条显示。

        // 短信验证码的验证 id
        QString currentVerifyCodeId = ""; ///< 网关发短信时返回的标识，与用户填写的验证码一起提交。

        // 让 DataCenter 持有 NetClient 实例.
        network::NetClient netClient; ///< 数据中心持有的通信对象，实际的 HTTP 请求与推送接收由它完成。

    public:
        // 初始化数据文件
        void initDataFile();
        // 存储数据到文件中
        void saveDataFile();
        // 从数据文件中加载数据到内存
        void loadDataFile();
        // 清空未读消息数目
        void clearUnread(const QString &chatSessionId);
        // 增加未读消息数目
        void addUnread(const QString &chatSessionId);
        // 获取未读消息数目
        int getUnread(const QString &chatSessionId);

        // 获取到当前的登录会话id
        /// 返回登录认证使用的 ID，聊天对象另由当前会话 ID 确定。
        const QString &getLoginSessionId() const
        {
            return loginSessionId;
        }

        // 验证网络连通性
        void ping() { netClient.ping(); }

        // 针对 netclient 中的 websocket 进行初始化.
        void initWebsocket();
        // [联调修改]
        void closeWebsocket();

        //////////////////////////////////////////////////////
        /// 核心函数
        //////////////////////////////////////////////////////

        // 通过网络获取到用户的个人信息, 该函数是一个 "异步" 的函数, 只负责把 HTTP 请求发出去就不管了.
        void getMyselfAsync();
        UserInfo *getMyself();
        void resetMyself(std::shared_ptr<xingguichutu_im::GetUserInfoRsp> resp);

        // 获取好友列表
        void getFriendListAsync();
        QList<UserInfo> *getFriendList();
        void resetFriendList(std::shared_ptr<xingguichutu_im::GetFriendListRsp> resp);

        // 获取会话列表
        void getChatSessionListAsync();
        QList<ChatSessionInfo> *getChatSessionList();
        void resetChatSessionList(std::shared_ptr<xingguichutu_im::GetChatSessionListRsp> resp);

        // 获取好友申请列表
        void getApplyListAsync();
        QList<UserInfo> *getApplyList();
        void resetApplyList(std::shared_ptr<xingguichutu_im::GetPendingFriendEventListRsp> resp);

        // 获取最近消息列表
        void getRecentMessageListAsync(const QString &chatSessionId, bool updateUI);
        QList<Message> *getRecentMessageList(const QString &chatSessionId);
        void resetRecentMessageList(const QString &chatSessionId, std::shared_ptr<xingguichutu_im::GetRecentMsgRsp> resp);

        // 发送消息给服务器
        void sendTextMessageAsync(const QString &chatSessionId, const QString &content);
        void sendImageMessageAsync(const QString &chatSessionId, const QByteArray &content);
        void sendFileMessageAsync(const QString &chatSessionId, const QString &fileName, const QByteArray &content);
        void sendSpeechMessageAsync(const QString &chatSessionid, const QByteArray &content);

        // 修改用户昵称
        void changeNicknameAsync(const QString &nickname);
        void resetNickname(const QString &nickname);

        // 修改用户签名
        void changeDescriptionAsync(const QString &desc);
        void resetDescription(const QString &desc);

        // 获取短信验证码
        void getVerifyCodeAsync(const QString &phone);
        void resetVerifyCodeId(const QString &verifyCodeId);
        // 获取 verifyCodeId
        const QString &getVerifyCodeId();

        // 修改手机号码
        void changePhoneAsync(const QString &phone, const QString &verifyCodeId, const QString &verifyCode);
        void resetPhone(const QString &phone);

        // 修改头像
        void changeAvatarAsync(const QByteArray &imageBytes);
        void resetAvatar(const QByteArray &avatar);

        // 删除好友
        void deleteFriendAsync(const QString &userId);
        void removeFriend(const QString &userId);

        // 发送好友申请
        void addFriendApplyAsync(const QString &userId);

        // 发送同意好友申请操作
        void acceptFriendApplyAsync(const QString &userId);
        UserInfo removeFromApplyList(const QString &userId);

        // 拒绝好友申请操作
        void rejectFriendApplyAsync(const QString &userId);

        // 创建群聊
        void createGroupChatSessionAsync(const QList<QString> &userIdList);

        // 获取会话的成员列表
        void getMemberListAsync(const QString &chatSessionId);
        QList<UserInfo> *getMemberList(const QString &chatSessionId);
        void resetMemberList(const QString &chatSessionId, const QList<xingguichutu_im::UserInfo> &memberList);

        // 搜索用户
        void searchUserAsync(const QString &searchKey);
        QList<UserInfo> *getSearchUserResult();
        void resetSearchUserResult(const QList<xingguichutu_im::UserInfo> &userList);

        // 搜索历史消息
        void searchMessageAsync(const QString &searchKey);
        void searchMessageByTimeAsync(const QDateTime &begTime, const QDateTime &endTime);
        QList<Message> *getSearchMessageResult();
        void resetSearchMessageResult(const QList<xingguichutu_im::MessageInfo> &msgList);

        // 登录注册
        void userLoginAsync(const QString &username, const QString &password);
        void resetLoginSessionId(const QString &loginSessionId);
        void userRegisterAsync(const QString &username, const QString &password);
        void phoneLoginAsync(const QString &phone, const QString &verifyCode);
        void phoneRegisterAsync(const QString &phone, const QString &verifyCode);

        // 获取单个文件
        void getSingleFileAsync(const QString &fileId);

        // 语音转文字
        void speechConvertTextAsync(const QString &fileId, const QByteArray &content);

        //////////////////////////////////////////////////////////////////
        /// 辅助函数
        //////////////////////////////////////////////////////////////////

        // 根据会话 id 查询会话信息
        ChatSessionInfo *findChatSessionById(const QString &chatSessionId);
        // 根据用户 id 查询会话信息
        ChatSessionInfo *findChatSessionByUserId(const QString &userId);
        // 把指定的会话信息, 放到列表头部.
        void topChatSessionInfo(const ChatSessionInfo &chatSessionInfo);
        // 根据用户 id 查询好友信息
        UserInfo *findFriendById(const QString &userId);

        // 设置/获取当前选中的会话
        void setCurrentChatSessionId(const QString &chatSessionId);
        const QString &getCurrentChatSessionId();

        // 添加消息到 DataCenter 中
        void addMessage(const Message &message);

    signals:
        // 自定义信号
        /// 本人资料的结果已返回。
        void getMyselfDone();
        /// 好友列表的结果已返回。已连接的槽包括 MainWidget::updateFriendList。
        void getFriendListDone();
        /// 聊天会话列表的结果已返回。已连接的槽包括 MainWidget::updateChatSessionList。
        void getChatSessionListDone();
        /// 待处理的好友申请的结果已返回。已连接的槽包括 MainWidget::updateApplyList。
        void getApplyListDone();
        /// 所选会话的最近消息已就绪。已连接的槽包括 MainWidget::updateRecentMessage。
        void getRecentMessageListDone(const QString &chatSessionId);
        /// 为来信补取最近消息结束，继续处理未读或显示。已连接的槽包括 NetClient::receiveMessage。
        void getRecentMessageListDoneNoUI(const QString &chatSessionId);
        /// 发送请求已成功，参数保留了本地消息类型与原始内容。已连接的槽包括 MessageEditArea::addSelfMessage。
        void sendMessageDone(MessageType messageType, const QByteArray &content, const QString &extraInfo);
        /// 更新对应聊天的预览和未读提示。已连接的槽包括 SessionItem::updateLastMessage。
        void updateLastMessage(const QString &chatSessionId);
        /// 正打开的聊天收到了新消息。已连接的槽包括 MessageEditArea::addOtherMessage。
        void receiveMessageDone(const Message &lastMessage);
        /// 修改昵称的结果已返回。已连接的槽包括 SelfInfoWidget::clickNameSubmitBtnDone。
        void changeNicknameDone();
        /// 修改签名的结果已返回。已连接的槽包括 SelfInfoWidget::chickDescSubmitBtnDone。
        void changeDescriptionDone();
        /// 申请短信验证码的结果已返回。已连接的槽包括 PhoneLoginWidget::sendVerifyCodeDone。
        void getVerifyCodeDone();
        /// 绑定手机号的结果已返回。已连接的槽包括 SelfInfoWidget::clickPhoneSubmitBtnDone。
        void changePhoneDone();
        /// 更新头像的结果已返回。已连接的槽包括 SelfInfoWidget::clickAvatarBtnDone。
        void changeAvatarDone();
        /// 删除好友的结果已返回。
        void deleteFriendDone();
        /// 删除关系后清空当前聊天。
        void clearCurrentSession();
        /// 发起好友申请的结果已返回。
        void addFriendApplyDone();
        /// 收到好友申请并更新了申请列表。
        void receiveFriendApplyDone();
        /// 同意好友申请的结果已返回。
        void acceptFriendApplyDone();
        /// 拒绝好友申请的结果已返回。
        void rejectFriendApplyDone();
        /// 好友申请有了处理结果，参数标明对方昵称和决定。
        void receiveFriendProcessDone(const QString &nickname, bool agree);
        /// 创建群聊的结果已返回。
        void createGroupChatSessionDone();
        /// 新会话已写入已加载的会话列表。
        void receiveSessionCreateDone();
        /// 当前群的成员的结果已返回。已连接的槽包括 GroupSessionDetailWidget::initMembers。
        void getMemberListDone(const QString &chatSessionId);
        /// 按关键词查找用户的结果已返回。已连接的槽包括 AddFriendDialog::clickSearchBtnDone。
        void searchUserDone();
        /// 按关键词检索历史消息的结果已返回。已连接的槽包括 HistoryMessageWidget::clickSearchBtnDone。
        void searchMessageDone();
        /// 账号登录的结果已返回。已连接的槽包括 LoginWidget::userLoginDone。
        void userLoginDone(bool ok, const QString &reason);
        /// 注册账号的结果已返回。已连接的槽包括 LoginWidget::userRegisterDone。
        void userRegisterDone(bool ok, const QString &reason);
        /// 手机登录的结果已返回。已连接的槽包括 PhoneLoginWidget::phoneLoginDone。
        void phoneLoginDone(bool ok, const QString &reason);
        /// 注册手机账号的结果已返回。已连接的槽包括 PhoneLoginWidget::phoneRegisterDone。
        void phoneRegisterDone(bool ok, const QString &reason);
        /// 根据文件 ID 下载内容的结果已返回。已连接的槽包括 ImageButton::updateUI、FileLabel::getContentDone。
        void getSingleFileDone(const QString &fileId, const QByteArray &fileContent);
        /// 将语音字节送去识别的结果已返回。已连接的槽包括 MessageContentLabel::speechConvertTextDone。
        void speechConvertTextDone(const QString &fileId, const QString &text);
    };

} // end namespace

#endif // DATACENTER_H
