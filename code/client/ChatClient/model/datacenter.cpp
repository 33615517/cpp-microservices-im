#include "datacenter.h"
#include <QStandardPaths>
#include <QFile>
#include <QDir>
#include <QJsonObject>
#include <QJsonDocument>
#include <QCryptographicHash>
namespace model
{

    DataCenter *DataCenter::instance = nullptr;

    /// 返回共享实例，首次调用时才创建，多个窗口因此使用同一份状态。
    DataCenter *DataCenter::getInstance()
    {
        if (instance == nullptr)
        {
            instance = new DataCenter();
        }
        return instance;
    }

    /// 释放数据中心拥有的用户、列表和按会话建立的缓存。
    DataCenter::~DataCenter()
    {
        // 释放所有的成员
        // 此处不必判定 nullptr, 直接 delete 即可!
        // C++ 标准中明确规定, 针对 nullptr 进行 delete, 是合法行为, 不会有任何副作用.
        delete myself;
        delete friendList;
        delete chatSessionList;
        delete memberList;
        delete applyList;
        delete recentMessages;
        delete unreadMessageCount;
        delete searchUserResult;
        delete searchMessageResult;
    }

    /// 把自身交给 NetClient，分配按会话索引的缓存，再从本地文件恢复登录凭据和未读状态。
    DataCenter::DataCenter() : netClient(this)
    {
        // 此处只是把这几个 hash 类型的属性 new 出实例. 其他的 QList 类型的属性, 都暂时不实例化.
        // 主要是为了使用 nullptr 表示 "非法状态"
        // 对于 hash 来说, 不关心整个 QHash 是否是 nullptr, 而是关心, 某个 key 对应的 value 是否存在~~
        // 通过 key 是否存在, 也能表示该值是否有效.
        recentMessages = new QHash<QString, QList<Message>>();
        memberList = new QHash<QString, QList<UserInfo>>();
        unreadMessageCount = new QHash<QString, int>();

        // 加载数据
        //  loadDataFile();
    }

    QString DataCenter::dataFilePath() const
    {
        if (myself == nullptr || myself->userId.isEmpty())
        {
            return {};
        }

        const QString base = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        if (base.isEmpty())
        {
            return {};
        }

        const auto hash = QCryptographicHash::hash(myself->userId.toUtf8(), QCryptographicHash::Sha256);
        const QString accountKey = QString::fromLatin1(hash.toHex());

        return QDir(base).filePath(QStringLiteral("accounts/%1").arg(accountKey));
    }

    /// 在应用数据目录创建初始 JSON 文件，供后续读取或覆盖保存。
    void DataCenter::initDataFile()
    {
        // 构造出文件的路径, 使用 appData 存储文件
        QString basePath = DataCenter::dataFilePath();
        QString filePath = basePath + "/ChatClient.json";
        LOG() << "filePath=" << filePath;

        QDir dir;
        if (!dir.exists(basePath))
        {
            dir.mkpath(basePath);
        }

        // 构造好文件路径之后, 把文件创建出来.
        // 写方式打开, 并且写入初始内容
        QFile file(filePath);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        {
            LOG() << "打开文件失败!" << file.errorString();
            return;
        }
        // 打开成功, 写入初始内容.
        QString data = "{\n\n}";
        file.write(data.toUtf8());
        file.close();
    }

    /// 把登录会话 ID 和各会话未读数序列化到 ChatClient.json。
    void DataCenter::saveDataFile()
    {
        QString filePath = DataCenter::dataFilePath() + "/ChatClient.json";

        QFile file(filePath);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        {
            LOG() << "文件打开失败! " << file.errorString();
            return;
        }

        // 按照 json 格式来写入数据.
        // 这个对象就可以当做 map 一样来使用.
        QJsonObject jsonObj;
        jsonObj["loginSessionId"] = loginSessionId;

        QJsonObject jsonUnread;
        for (auto it = unreadMessageCount->begin(); it != unreadMessageCount->end(); ++it)
        {
            // 注意 Qt 的迭代器使用细节和 STL 略有差别. 此处不是使用 first / second 的方式
            jsonUnread[it.key()] = it.value();
        }
        // 按聊天 ID 保存每个未读计数。重新打开窗口时可恢复角标，具体消息仍从网关加载。
        jsonObj["unread"] = jsonUnread;

        // 把 json 写入文件了
        QJsonDocument jsonDoc(jsonObj);
        QString s = jsonDoc.toJson();
        file.write(s.toUtf8());

        // 关闭文件
        file.close();
    }

    // 加载文件, 是在 DataCenter 被实例化的时候, 调用执行的
    /// 构造数据中心时从 JSON 恢复登录标识和未读数，首次使用时先建立文件。
    void DataCenter::loadDataFile()
    {
        // 确保在加载之前, 先针对文件进行初始化操作.
        QString filePath = DataCenter::dataFilePath() + "/ChatClient.json";

        // 判定文件是否存在, 不存在则初始化, 并创建出新的空白的 json 文件
        QFileInfo fileInfo(filePath);
        if (!fileInfo.exists())
        {
            initDataFile();
        }

        // 读方式打开文件
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        {
            LOG() << "打开文件失败! " << file.errorString();
            return;
        }

        // 读取到文件内容, 解析为 JSON 对象
        QJsonDocument jsonDoc = QJsonDocument::fromJson(file.readAll());
        if (jsonDoc.isNull())
        {
            LOG() << "解析 JSON 文件失败! JSON 文件格式有错误!";
            file.close();
            return;
        }

        QJsonObject jsonObj = jsonDoc.object();
        //        this->loginSessionId = jsonObj["loginSessionId"].toString();
        // LOG() << "loginSessionId=" << this->loginSessionId;

        this->unreadMessageCount->clear();
        QJsonObject jsonUnread = jsonObj["unread"].toObject();
        for (auto it = jsonUnread.begin(); it != jsonUnread.end(); ++it)
        {
            this->unreadMessageCount->insert(it.key(), it.value().toInt());
        }

        file.close();
    }

    /// 打开会话后按聊天 ID 清零未读数，并保存结果。
    void DataCenter::clearUnread(const QString &chatSessionId)
    {
        (*unreadMessageCount)[chatSessionId] = 0;

        // 手动保存一下结果到文件中.
        saveDataFile();
    }

    /// 来信属于其他会话时按 ID 累加未读并保存。
    void DataCenter::addUnread(const QString &chatSessionId)
    {
        ++(*unreadMessageCount)[chatSessionId];

        // 手动保存一下结果到文件.
        saveDataFile();
    }

    /// 返回指定聊天的未读条数，供列表决定如何显示。
    int DataCenter::getUnread(const QString &chatSessionId)
    {
        return (*unreadMessageCount)[chatSessionId];
    }

    /// 登录后的主窗口经 DataCenter 启动长连接，连接成功后发送身份认证。
    void DataCenter::initWebsocket()
    {
        netClient.initWebsocket();
    }

    // [联调修改]
    /// 关闭用于接收网关推送的长连接。
    void DataCenter::closeWebsocket()
    {
        netClient.closeWebsocket();
    }

    /// 主窗口初始化时使用登录凭据请求本人资料，返回的用户 ID 和头像也会用于构造本地消息。
    void DataCenter::getMyselfAsync()
    {
        // 注意! DataCenter 只是负责 "处理数据", 真正访问网络进行通信, 需要通过 NetClient
        netClient.getMyself(loginSessionId);
    }

    /// 供界面读取本人资料，返回当前缓存供调用方使用。
    UserInfo *DataCenter::getMyself()
    {
        return myself;
    }

    /// 网络回复到达后更新本人资料，供后续界面或请求取用。
    void DataCenter::resetMyself(std::shared_ptr<xingguichutu_im::GetUserInfoRsp> resp)
    {
        if (myself == nullptr)
        {
            myself = new UserInfo();
        }
        const xingguichutu_im::UserInfo &userInfo = resp->userInfo();
        myself->load(userInfo); // 这里拿到 userId
        loadDataFile();         // 从该账号的文件恢复未读数
        saveDataFile();         // 保存本次登录的新凭据和未读数
    }

    /// 好友标签需要数据时，请 NetClient 用登录凭据取好友列表，结果写回 friendList。
    void DataCenter::getFriendListAsync()
    {
        netClient.getFriendList(loginSessionId);
    }

    /// 供界面读取好友列表，返回当前缓存供调用方使用。
    QList<UserInfo> *DataCenter::getFriendList()
    {
        return friendList;
    }

    /// 网络回复到达后更新好友列表，供后续界面或请求取用。
    void DataCenter::resetFriendList(std::shared_ptr<xingguichutu_im::GetFriendListRsp> resp)
    {
        if (friendList == nullptr)
        {
            friendList = new QList<UserInfo>();
        }
        friendList->clear();

        const auto &friendListPB = resp->friendList();
        for (const auto &f : friendListPB)
        {
            UserInfo userInfo;
            userInfo.load(f);
            friendList->push_back(userInfo);
        }
    }

    /// 主窗口向网关取可见会话，列表完成信号会触发条目刷新。
    void DataCenter::getChatSessionListAsync()
    {
        netClient.getChatSessionList(loginSessionId);
    }

    /// 供界面读取聊天会话列表，返回当前缓存供调用方使用。
    QList<ChatSessionInfo> *DataCenter::getChatSessionList()
    {
        return chatSessionList;
    }

    /// 网络回复到达后更新会话列表，供后续界面或请求取用。
    void DataCenter::resetChatSessionList(std::shared_ptr<xingguichutu_im::GetChatSessionListRsp> resp)
    {
        if (chatSessionList == nullptr)
        {
            chatSessionList = new QList<ChatSessionInfo>();
        }
        chatSessionList->clear();

        auto &chatSessionListPB = resp->chatSessionInfoList();
        for (auto &c : chatSessionListPB)
        {
            ChatSessionInfo chatSessionInfo;
            chatSessionInfo.load(c);
            chatSessionList->push_back(chatSessionInfo);
        }
    }

    /// 查询需要本人处理的好友申请，申请人资料随后进入 applyList。
    void DataCenter::getApplyListAsync()
    {
        netClient.getApplyList(loginSessionId);
    }

    /// 供界面读取待处理的好友申请，返回当前缓存供调用方使用。
    QList<UserInfo> *DataCenter::getApplyList()
    {
        return applyList;
    }

    /// 网络回复到达后更新待处理申请，供后续界面或请求取用。
    void DataCenter::resetApplyList(std::shared_ptr<xingguichutu_im::GetPendingFriendEventListRsp> resp)
    {
        if (applyList == nullptr)
        {
            applyList = new QList<UserInfo>();
        }
        applyList->clear();

        auto &eventList = resp->event();
        for (auto &event : eventList)
        {
            UserInfo userInfo;
            userInfo.load(event.sender());
            applyList->push_back(userInfo);
        }
    }

    /// 按 chatSessionId 拉取最近记录。updateUI 决定回复后刷新聊天区，还是继续处理一条后台来信。
    void DataCenter::getRecentMessageListAsync(const QString &chatSessionId, bool updateUI)
    {
        netClient.getRecentMessageList(loginSessionId, chatSessionId, updateUI);
    }

    /// 供界面读取指定会话的最近消息，返回当前缓存供调用方使用。
    QList<Message> *DataCenter::getRecentMessageList(const QString &chatSessionId)
    {
        if (!recentMessages->contains(chatSessionId))
        {
            return nullptr;
        }
        return &(*recentMessages)[chatSessionId];
    }

    /// 网络回复到达后更新该聊天的最近消息，供后续界面或请求取用。
    void DataCenter::resetRecentMessageList(const QString &chatSessionId, std::shared_ptr<xingguichutu_im::GetRecentMsgRsp> resp)
    {
        // 拿到 chatSessionId 对应的消息列表, 并清空
        // 注意此处务必是引用类型, 才是修改哈希表内部的内容.
        QList<Message> &messageList = (*recentMessages)[chatSessionId];
        messageList.clear();

        // 遍历响应结果的列表
        for (auto &m : resp->msgList())
        {
            Message message;
            message.load(m);

            messageList.push_back(message);
        }
    }

    /// 将编辑框的 QString 转为 UTF-8，连同聊天 ID 和 TEXT_TYPE 交给 NetClient::sendMessage。
    void DataCenter::sendTextMessageAsync(const QString &chatSessionId, const QString &content)
    {
        netClient.sendMessage(loginSessionId, chatSessionId, MessageType::TEXT_TYPE, content.toUtf8(), "");
    }

    /// 图片字节随 IMAGE_TYPE 进入新消息请求，聊天 ID 指明发往哪一段会话。
    void DataCenter::sendImageMessageAsync(const QString &chatSessionId, const QByteArray &content)
    {
        netClient.sendMessage(loginSessionId, chatSessionId, MessageType::IMAGE_TYPE, content, "");
    }

    /// 发送文件时把文件名放在额外参数中，文件字节仍作为正文交给网络层。
    void DataCenter::sendFileMessageAsync(const QString &chatSessionId, const QString &fileName, const QByteArray &content)
    {
        netClient.sendMessage(loginSessionId, chatSessionId, MessageType::FILE_TYPE, content, fileName);
    }

    /// 录音完成后把 PCM 字节和聊天 ID 交给网络层，消息类型设为 SPEECH_TYPE。
    void DataCenter::sendSpeechMessageAsync(const QString &chatSessionid, const QByteArray &content)
    {
        netClient.sendMessage(loginSessionId, chatSessionid, MessageType::SPEECH_TYPE, content, "");
    }

    /// 资料页提交新昵称后，由数据中心补上登录凭据，等回复成功后再更新本人资料。
    void DataCenter::changeNicknameAsync(const QString &nickname)
    {
        netClient.changeNickname(loginSessionId, nickname);
    }

    /// 网络回复到达后更新本人昵称，供后续界面或请求取用。
    void DataCenter::resetNickname(const QString &nickname)
    {
        if (myself == nullptr)
        {
            return;
        }
        myself->nickname = nickname;
    }

    /// 资料页提交的新签名随登录凭据发给网关，成功信号触发显示更新。
    void DataCenter::changeDescriptionAsync(const QString &desc)
    {
        netClient.changeDescription(loginSessionId, desc);
    }

    /// 网络回复到达后更新个人签名，供后续界面或请求取用。
    void DataCenter::resetDescription(const QString &desc)
    {
        if (myself == nullptr)
        {
            return;
        }
        myself->description = desc;
    }

    /// 按手机号申请短信。服务器返回本次验证的 ID，手机表单随后要把它与验证码一起提交。
    void DataCenter::getVerifyCodeAsync(const QString &phone)
    {
        // 这个操作, 不需要传入 loginSessionId
        // 后续还需要实现通过手机验证码登录. 登录的时候, 没有 loginSessionId 的
        netClient.getVerifyCode(phone);
    }

    /// 网络回复到达后更新本轮短信验证标识，供后续界面或请求取用。
    void DataCenter::resetVerifyCodeId(const QString &verifyCodeId)
    {
        this->currentVerifyCodeId = verifyCodeId;
    }

    /// 供界面读取短信验证标识，返回当前缓存供调用方使用。
    const QString &DataCenter::getVerifyCodeId()
    {
        return currentVerifyCodeId;
    }

    /// 提交新号码、本次短信的标识及用户填写的验证码，请网关更新绑定。
    void DataCenter::changePhoneAsync(const QString &phone, const QString &verifyCodeId, const QString &verifyCode)
    {
        netClient.changePhone(loginSessionId, phone, verifyCodeId, verifyCode);
    }

    /// 网络回复到达后更新绑定号码，供后续界面或请求取用。
    void DataCenter::resetPhone(const QString &phone)
    {
        if (myself == nullptr)
        {
            return;
        }
        myself->phone = phone;
    }

    /// 把用户选取的头像图片字节连同登录凭据交给网络层。
    void DataCenter::changeAvatarAsync(const QByteArray &imageBytes)
    {
        netClient.changeAvatar(loginSessionId, imageBytes);
    }

    /// 网络回复到达后更新本人头像，供后续界面或请求取用。
    void DataCenter::resetAvatar(const QByteArray &avatar)
    {
        if (myself == nullptr)
        {
            return;
        }
        myself->avatar = makeIcon(avatar);
    }

    /// 资料窗提供被删除好友的用户 ID，网关根据登录凭据识别发起人。
    void DataCenter::deleteFriendAsync(const QString &userId)
    {
        netClient.deleteFriend(loginSessionId, userId);
    }

    /// 从好友和会话缓存中移除对应项，必要时通知界面清除当前聊天。
    void DataCenter::removeFriend(const QString &userId)
    {
        // 遍历 friendList, 删除其中匹配的元素即可.
        if (friendList == nullptr || chatSessionList == nullptr)
        {
            return;
        }
        friendList->removeIf([=](const UserInfo &userInfo)
                             {
            // 返回 true 要删除的元素. false 直接跳过不删除.
            return userInfo.userId == userId; });

        // 还要考虑会话列表.
        // 没有好友, 保留会话, 后续往会话里发消息啥的, 就都不好处理了.
        // 删除会话操作, 客户端和服务器分别都会删除.
        chatSessionList->removeIf([=](const ChatSessionInfo &chatSessionInfo)
                                  {
            if (chatSessionInfo.userId == "")
            {
                // 群聊, 不受影响
                return false;
            }
            if (chatSessionInfo.userId == userId)
            {
                // 当前这个会话要删除了, 并且要删除的会话又是选中的会话, 才真正清空当前会话
                // 此处如果删除的会话, 正好是用户正在选中的会话, 此时就需要把当前选中会话的内容(标题和消息列表)都清空
                if (chatSessionInfo.chatSessionId == this->currentChatSessionId)
                {
                    emit this->clearCurrentSession();
                }
                return true;
            }
            return false; });
    }

    /// 搜索结果行提供目标用户 ID，本人的身份由登录凭据确定。
    void DataCenter::addFriendApplyAsync(const QString &userId)
    {
        netClient.addFriendApply(loginSessionId, userId);
    }

    /// 同意申请时传入申请人的 ID。网络层在同一处理接口上把 agree 设为 true。
    void DataCenter::acceptFriendApplyAsync(const QString &userId)
    {
        netClient.acceptFriendApply(loginSessionId, userId);
    }

    /// 按申请人 ID 从待处理列表取出资料并移除对应项。
    UserInfo DataCenter::removeFromApplyList(const QString &userId)
    {
        if (applyList == nullptr)
        {
            return UserInfo();
        }

        for (auto it = applyList->begin(); it != applyList->end(); ++it)
        {
            if (it->userId == userId)
            {
                // 复制以下这个要删除的对象. 以备进行返回.
                UserInfo toDelete = *it;
                applyList->erase(it);
                return toDelete;
            }
        }
        return UserInfo();
    }

    /// 拒绝申请时同样传入申请人 ID，网络层把 agree 设为 false。
    void DataCenter::rejectFriendApplyAsync(const QString &userId)
    {
        netClient.rejectFriendApply(loginSessionId, userId);
    }

    /// 将选人窗口汇总的成员 ID 列表交给网络层，实际会话信息随后由网关推送。
    void DataCenter::createGroupChatSessionAsync(const QList<QString> &userIdList)
    {
        netClient.createGroupChatSession(loginSessionId, userIdList);
    }

    /// 群详情传入聊天 ID，结果按这个 ID 写入成员缓存。
    void DataCenter::getMemberListAsync(const QString &chatSessionId)
    {
        netClient.getMemberList(loginSessionId, chatSessionId);
    }

    /// 供界面读取当前群的成员，返回当前缓存供调用方使用。
    QList<UserInfo> *DataCenter::getMemberList(const QString &chatSessionId)
    {
        if (!this->memberList->contains(chatSessionId))
        {
            return nullptr;
        }
        return &(*this->memberList)[chatSessionId];
    }

    /// 网络回复到达后更新该群的成员列表，供后续界面或请求取用。
    void DataCenter::resetMemberList(const QString &chatSessionId, const QList<xingguichutu_im::UserInfo> &memberList)
    {
        // 根据 chatSessionId, 这个 key, 得到对应的 value (QList)
        QList<UserInfo> &currentMemberList = (*this->memberList)[chatSessionId];
        currentMemberList.clear();

        for (const auto &m : memberList)
        {
            UserInfo userInfo;
            userInfo.load(m);
            currentMemberList.push_back(userInfo);
        }
    }

    /// 添加好友窗口按关键词搜索用户，结果回到 searchUserResult 后再填充界面。
    void DataCenter::searchUserAsync(const QString &searchKey)
    {
        netClient.searchUser(loginSessionId, searchKey);
    }

    /// 供界面读取用户搜索结果，返回当前缓存供调用方使用。
    QList<UserInfo> *DataCenter::getSearchUserResult()
    {
        return searchUserResult;
    }

    /// 网络回复到达后更新用户检索结果，供后续界面或请求取用。
    void DataCenter::resetSearchUserResult(const QList<xingguichutu_im::UserInfo> &userList)
    {
        if (searchUserResult == nullptr)
        {
            searchUserResult = new QList<UserInfo>();
        }
        searchUserResult->clear();

        for (const auto &u : userList)
        {
            UserInfo userInfo;
            userInfo.load(u);
            searchUserResult->push_back(userInfo);
        }
    }

    /// 历史窗口只提供关键词，数据中心补上当前聊天 ID，使检索限定在正在看的会话。
    void DataCenter::searchMessageAsync(const QString &searchKey)
    {
        // 搜索的历史消息, 根据会话来组织的.
        netClient.searchMessage(loginSessionId, this->currentChatSessionId, searchKey);
    }

    /// 以当前聊天 ID 和起止时间查询历史记录，网络层负责转换成秒级时间戳。
    void DataCenter::searchMessageByTimeAsync(const QDateTime &begTime, const QDateTime &endTime)
    {
        netClient.searchMessageByTime(loginSessionId, currentChatSessionId, begTime, endTime);
    }

    /// 供界面读取历史消息搜索结果，返回当前缓存供调用方使用。
    QList<Message> *DataCenter::getSearchMessageResult()
    {
        return searchMessageResult;
    }

    /// 网络回复到达后更新消息检索结果，供后续界面或请求取用。
    void DataCenter::resetSearchMessageResult(const QList<xingguichutu_im::MessageInfo> &msgList)
    {
        if (this->searchMessageResult == nullptr)
        {
            this->searchMessageResult = new QList<Message>();
        }
        this->searchMessageResult->clear();

        for (const auto &m : msgList)
        {
            Message message;
            message.load(m);
            searchMessageResult->push_back(message);
        }
    }

    /// 账号表单传入用户名和密码。此时尚未取得本次登录凭据，凭据由成功响应提供。
    void DataCenter::userLoginAsync(const QString &username, const QString &password)
    {
        // 登录操作, 没有 loginSessionId.
        // 登录成功之后, 服务器才会返回 loginSessionId
        netClient.userLogin(username, password);
    }

    /// 保存网关返回的登录凭据并写入本地数据文件。
    void DataCenter::resetLoginSessionId(const QString &loginSessionId)
    {
        this->loginSessionId = loginSessionId;

        // 一旦会话 id 改变, 就需要保存到硬盘上.
        // saveDataFile();
    }

    /// 提交账号及密码创建用户，注册结果通过信号返回给当前表单。
    void DataCenter::userRegisterAsync(const QString &username, const QString &password)
    {
        netClient.userRegister(username, password);
    }

    /// 将手机号、数据中心保存的短信验证标识和用户输入的验证码一起提交。
    void DataCenter::phoneLoginAsync(const QString &phone, const QString &verifyCode)
    {
        netClient.phoneLogin(phone, this->currentVerifyCodeId, verifyCode);
    }

    /// 用本轮短信的标识配合手机号和验证码，向网关申请注册。
    void DataCenter::phoneRegisterAsync(const QString &phone, const QString &verifyCode)
    {
        netClient.phoneRegister(phone, this->currentVerifyCodeId, verifyCode);
    }

    /// 用 fileId 请求原始内容。返回信号同时带回 ID，多个气泡可以认出自己的字节。
    void DataCenter::getSingleFileAsync(const QString &fileId)
    {
        netClient.getSingleFile(loginSessionId, fileId);
    }

    /// 将语音内容交给识别接口。fileId 留给回复回调匹配气泡，HTTP 正文中提交的是语音字节。
    void DataCenter::speechConvertTextAsync(const QString &fileId, const QByteArray &content)
    {
        netClient.speechConvertText(loginSessionId, fileId, content);
    }

    /// 按聊天 ID 在会话列表定位记录，返回匹配项或空指针。
    ChatSessionInfo *DataCenter::findChatSessionById(const QString &chatSessionId)
    {
        if (chatSessionList == nullptr)
        {
            return nullptr;
        }
        for (auto &info : *chatSessionList)
        {
            if (info.chatSessionId == chatSessionId)
            {
                return &info;
            }
        }
        return nullptr;
    }

    /// 根据单聊对端的用户 ID 定位对应会话。
    ChatSessionInfo *DataCenter::findChatSessionByUserId(const QString &userId)
    {
        if (chatSessionList == nullptr)
        {
            return nullptr;
        }
        for (auto &info : *chatSessionList)
        {
            if (info.userId == userId)
            {
                return &info;
            }
        }
        return nullptr;
    }

    /// 把指定会话放到列表首位，供主窗口切换并选中。
    void DataCenter::topChatSessionInfo(const ChatSessionInfo &chatSessionInfo)
    {
        if (chatSessionList == nullptr)
        {
            return;
        }

        // 1. 把这个元素从列表中找到
        auto it = chatSessionList->begin();
        for (; it != chatSessionList->end(); ++it)
        {
            if (it->chatSessionId == chatSessionInfo.chatSessionId)
            {
                break;
            }
        }

        if (it == chatSessionList->end())
        {
            // 上面的循环没有找到匹配的元素, 直接返回. 正常来说, 不会走这个逻辑的.
            return;
        }

        // 2. 把这个元素备份一下, 然后删除
        ChatSessionInfo backup = chatSessionInfo;
        chatSessionList->erase(it);

        // 3. 把备份的元素, 插入到头部
        chatSessionList->push_front(backup);
    }

    /// 遍历已加载的好友资料，返回匹配用户的指针。
    UserInfo *DataCenter::findFriendById(const QString &userId)
    {
        if (this->friendList == nullptr)
        {
            return nullptr;
        }
        for (auto &f : *friendList)
        {
            if (f.userId == userId)
            {
                return &f;
            }
        }
        return nullptr;
    }

    /// 记住当前打开的聊天 ID，后续发送和未读判断都使用它。
    void DataCenter::setCurrentChatSessionId(const QString &chatSessionId)
    {
        this->currentChatSessionId = chatSessionId;
    }

    /// 将当前聊天目标交给编辑区或网络收信逻辑。
    const QString &DataCenter::getCurrentChatSessionId()
    {
        return this->currentChatSessionId;
    }

    /// 把传入的消息追加到对应会话的最近记录。
    void DataCenter::addMessage(const Message &message)
    {
        QList<Message> &messageList = (*recentMessages)[message.chatSessionId];
        messageList.push_back(message);
    }

} // end namespace
