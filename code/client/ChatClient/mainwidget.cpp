#include "mainwidget.h"
#include "sessionfriendarea.h"
#include "sessiondetailwidget.h"
#include "groupsessiondetailwidget.h"
#include "toast.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QCloseEvent>
#include "historymessagewidget.h"
#include "selfinfowidget.h"

#include "model/datacenter.h"
#ifndef TEST_GROUP_SESSION_DETAIL
#define TEST_GROUP_SESSION_DETAIL 0
#endif
using namespace model;
MainWidget *MainWidget::instance = nullptr;
MainWidget *MainWidget::getInstance()
{
    if (instance == nullptr)
    {
        instance = new MainWidget();
    }
    return instance;
}

MainWidget::MainWidget(QWidget *parent)
    : QWidget(parent)
{
    this->setWindowTitle("我的聊天室");
    this->setWindowIcon(QIcon(":/image/logo.png"));
    // 初始化主窗口的样式布局
    initMainWindow();
    // 初始化左侧窗口布局
    initLeftWindow();
    // 初始化中间窗口布局
    initMidWindow();
    // 初始化右侧窗口布局
    initRightWindow();
    // 初始化信号槽
    initSignalSlot();
    // 初始化 websocket
   // initWebsocket();
}

MainWidget::~MainWidget() = default;

void MainWidget::initMainWindow()
{
    QHBoxLayout *layout = new QHBoxLayout();
    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);
    this->setLayout(layout);
    windowLeft = new QWidget();
    windowMid = new QWidget();
    windowRight = new QWidget();

    windowLeft->setFixedWidth(70);
    windowMid->setFixedWidth(310);
    windowRight->setMinimumWidth(800);

    // windowLeft->setStyleSheet("QWidget { background-color: #E3E3E8}");
    // windowMid->setStyleSheet("QWidget { background-color: #E6E6E8}");
    // windowRight->setStyleSheet("QWidget { background-color: #FAFAFA}");
    windowLeft->setStyleSheet("QWidget { background-color: rgb(46, 46, 46); }");
    windowMid->setStyleSheet("QWidget { background-color: rgb(247, 247, 247); }");
    windowRight->setStyleSheet("QWidget { background-color: rgb(245, 245, 245); }");

    layout->addWidget(windowLeft);
    layout->addWidget(windowMid);
    layout->addWidget(windowRight);
}
/// Qt 通知主窗口即将关闭，在这里收尾当前连接。
void MainWidget::closeEvent(QCloseEvent *event)
{
    (void)event;
    DataCenter *dataCenter = DataCenter::getInstance();
    dataCenter->closeWebsocket();
}

void MainWidget::initLeftWindow()
{
    QVBoxLayout *layout = new QVBoxLayout();
    layout->setSpacing(20);
    layout->setContentsMargins(0, 50, 0, 0);
    windowLeft->setLayout(layout);

    // 添加用户头像
    userAvatar = new QPushButton();
    userAvatar->setFixedSize(45, 45);
    userAvatar->setIconSize(QSize(45, 45));
    userAvatar->setIcon(QIcon(":/image/defaultAvatar.png"));
    userAvatar->setStyleSheet("QPushButton { background-color: transparent; }");
    layout->addWidget(userAvatar, 1, Qt::AlignTop | Qt::AlignHCenter);

    // 添加会话按钮
    sessionTabBtn = new QPushButton();
    sessionTabBtn->setFixedSize(45, 45);
    sessionTabBtn->setIconSize(QSize(30, 30));
    sessionTabBtn->setIcon(QIcon(":/image/session_active.png"));
    sessionTabBtn->setStyleSheet("QPushButton { background-color: transparent; }");
    layout->addWidget(sessionTabBtn, 1, Qt::AlignTop | Qt::AlignHCenter);

    // 添加好友标签页按钮
    friendTabBtn = new QPushButton();
    friendTabBtn->setFixedSize(45, 45);
    friendTabBtn->setIconSize(QSize(30, 30));
    friendTabBtn->setIcon(QIcon(":/image/friend_inactive.png"));
    friendTabBtn->setStyleSheet("QPushButton { background-color: transparent; }");
    layout->addWidget(friendTabBtn, 1, Qt::AlignTop | Qt::AlignHCenter);

    // 添加好友申请标签页按钮
    applyTabBtn = new QPushButton();
    applyTabBtn->setFixedSize(45, 45);
    applyTabBtn->setIconSize(QSize(30, 30));
    applyTabBtn->setIcon(QIcon(":/image/apply_inactive.png"));
    applyTabBtn->setStyleSheet("QPushButton { background-color: transparent; }");
    layout->addWidget(applyTabBtn, 1, Qt::AlignTop | Qt::AlignHCenter);

    layout->addStretch(20);
}

void MainWidget::initMidWindow()
{
    QGridLayout *layout = new QGridLayout();
    layout->setContentsMargins(0, 20, 0, 0);
    layout->setHorizontalSpacing(0);
    layout->setVerticalSpacing(10);
    windowMid->setLayout(layout);
    windowMid->setStyleSheet("QWidget { border: none; }");

    searchEdit = new QLineEdit();
    searchEdit->setFixedHeight(30);
    searchEdit->setPlaceholderText("搜索");
    searchEdit->setStyleSheet("QLineEdit { border-radius: 5px; background-color: rgb(226, 226, 226); padding-left: 5px;}");

    addFriendBtn = new QPushButton();
    addFriendBtn->setFixedSize(30, 30);
    addFriendBtn->setIcon(QIcon(":/image/cross.png"));
    QString style = "QPushButton { border-radius: 5px; background-color: rgb(226, 226, 226); }";
    style += " QPushButton:pressed { background-color: rgb(240, 240, 240); }";
    addFriendBtn->setStyleSheet(style);

    sessionFriendArea = new SessionFriendArea();

    // 为了更灵活的控制边距, 只影响搜索框按钮这一行, 不影响下方列表这一行
    // 创建空白的 widget 填充到布局管理器中.
    QWidget *spacer1 = new QWidget();
    spacer1->setFixedWidth(10);
    QWidget *spacer2 = new QWidget();
    spacer2->setFixedWidth(10);
    QWidget *spacer3 = new QWidget();
    spacer3->setFixedWidth(10);

    layout->addWidget(spacer1, 0, 0);
    layout->addWidget(searchEdit, 0, 1);
    layout->addWidget(spacer2, 0, 2);
    layout->addWidget(addFriendBtn, 0, 3);
    layout->addWidget(spacer3, 0, 4);
    layout->addWidget(sessionFriendArea, 1, 0, 1, 5);
}

void MainWidget::initRightWindow()
{
    // 1. 创建右侧窗口的布局管理器
    QVBoxLayout *vlayout = new QVBoxLayout();
    vlayout->setSpacing(0);
    vlayout->setContentsMargins(0, 0, 0, 0);
    vlayout->setAlignment(Qt::AlignTop);
    windowRight->setLayout(vlayout);

    // 2. 创建上方标题栏
    QWidget *titleWidget = new QWidget();
    titleWidget->setFixedHeight(62);
    titleWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    titleWidget->setObjectName("titleWidget");
    titleWidget->setStyleSheet("#titleWidget { border-bottom: 1px solid rgb(230, 230, 230); border-left: 1px solid rgb(230, 230, 230); }");
    vlayout->addWidget(titleWidget);

    // 3. 给标题栏, 添加标题 label 和 一个按钮
    QHBoxLayout *hlayout = new QHBoxLayout();
    hlayout->setSpacing(0);
    // 使标题的 label 和 按钮距离左右两侧的边界, 有点间距.
    hlayout->setContentsMargins(10, 0, 10, 0);
    titleWidget->setLayout(hlayout);

    sessionTitleLabel = new QLabel();
    sessionTitleLabel->setStyleSheet("QLabel { font-size: 22px; border-bottom: 1px solid rgb(230, 230, 230);}");

    hlayout->addWidget(sessionTitleLabel);

    extraBtn = new QPushButton();
    extraBtn->setFixedSize(30, 30);
    extraBtn->setIconSize(QSize(30, 30));
    extraBtn->setIcon(QIcon(":/image/more.png"));
    extraBtn->setStyleSheet("QPushButton { border:none; background-color: rgb(245, 245, 245); } QPushButton:pressed { background-color: rgb(220, 220, 220); }");
    hlayout->addWidget(extraBtn);

    // 4. 添加消息展示区
    messageShowArea = new MessageShowArea();
    vlayout->addWidget(messageShowArea);

    // 5. 添加消息编辑区
    messageEditArea = new MessageEditArea();
    // 确保消息编辑区, 处于窗口的下方.
    vlayout->addWidget(messageEditArea, 0, Qt::AlignBottom);
}
/// 登录后的主窗口经 DataCenter 启动长连接，连接成功后发送身份认证。
void MainWidget::initWebsocket()
{
    DataCenter *dataCenter = DataCenter::getInstance();
    dataCenter->initWebsocket();
}
void MainWidget::initSignalSlot()
{
    model::DataCenter *dataCenter = model::DataCenter::getInstance();

    /////////////////////////////////////////////
    /// 连接信号槽, 处理标签页按钮切换的问题
    /////////////////////////////////////////////
    // sessionTabBtn 发出 clicked 时，MainWidget 执行 switchTabToSession。
    connect(sessionTabBtn, &QPushButton::clicked, this, &MainWidget::switchTabToSession);
    // friendTabBtn 发出 clicked 时，MainWidget 执行 switchTabToFriend。
    connect(friendTabBtn, &QPushButton::clicked, this, &MainWidget::switchTabToFriend);
    // applyTabBtn 发出 clicked 时，MainWidget 执行 switchTabToApply。
    connect(applyTabBtn, &QPushButton::clicked, this, &MainWidget::switchTabToApply);

    /////////////////////////////////////////////
    /// 点击自己的头像, 弹出对话框显示个人主页
    /////////////////////////////////////////////
    // userAvatar 发出 clicked 时，MainWidget 在回调中打开本人资料。
    connect(userAvatar, &QPushButton::clicked, this, [=]()
    {
        SelfInfoWidget *selfInfoWidget = new SelfInfoWidget(this);
        selfInfoWidget->exec(); // 弹出模态对话框
        // selfInfoWidget->show();     // 弹出非模态
    });

    /////////////////////////////////////////////
    /// 点击会话详情按钮, 弹出会话详情窗口
    /////////////////////////////////////////////
    // extraBtn 发出 clicked 时，MainWidget 在回调中按会话类型打开单聊或群聊详情。
    connect(extraBtn, &QPushButton::clicked, this, [=]()
    {
        // 判定当前会话是单聊还是群聊.
        // 获取到当前会话详细信息, 通过会话中的 userId 属性
        ChatSessionInfo* chatSessionInfo = dataCenter->findChatSessionById(dataCenter->getCurrentChatSessionId());
        if (chatSessionInfo == nullptr) {
            LOG() << "当前会话不存在, 无法弹出会话详情对话框";
            return;
        }

        bool isSingleChat = chatSessionInfo->userId != "";

        if (isSingleChat) {
            // 单聊, 弹出这个窗口
            UserInfo* userInfo = dataCenter->findFriendById(chatSessionInfo->userId);
            if (userInfo == nullptr) {
                LOG() << "单聊会话对应的用户不存在, 无法弹出会话详情窗口";
                return;
            }
            SessionDetailWidget* sessionDetailWidget = new SessionDetailWidget(this, *userInfo);
            sessionDetailWidget->exec();
        } else {
            // 群聊, 弹出另一个窗口
            GroupSessionDetailWidget* groupSessionDetailWidget = new GroupSessionDetailWidget(this);
            groupSessionDetailWidget->exec();
        }
    });

    /////////////////////////////////////////////
    /// 点击添加好友按钮, 弹出添加好友窗口
    /////////////////////////////////////////////
    // addFriendBtn 发出 clicked 时，MainWidget 在回调中打开用户搜索窗口。
    connect(addFriendBtn, &QPushButton::clicked, this, [=]()
    {
        AddFriendDialog* addFriendDialog = new AddFriendDialog(this);
        addFriendDialog->exec();
    });

    /////////////////////////////////////////////
    /// 修改搜索框内容, 弹出添加好友对话框
    /////////////////////////////////////////////
    // searchEdit 发出 textEdited 时，MainWidget 在回调中根据输入处理搜索。
    connect(searchEdit, &QLineEdit::textEdited, this, [=]()
    {
        // 取出当前输入框的内容, 设置到新弹框的输入框里面
        const QString& searchKey = searchEdit->text();
        AddFriendDialog* addFriendDialog = new AddFriendDialog(this);
        addFriendDialog->setSearchKey(searchKey);
        // 清空主窗口的文本内容
        searchEdit->setText("");
        addFriendDialog->exec();
    });

    /////////////////////////////////////////////
    /// 获取个人信息
    /////////////////////////////////////////////
    // 提供一个具体的方法, 来获取到网络数据
    // dataCenter 发出 getMyselfDone 时，MainWidget 在回调中用本人资料刷新头像。
    connect(dataCenter, &DataCenter::getMyselfDone, this, [=]()
    {
        // 从 DataCenter 中拿到响应结果的 myself, 把里面的头像取出来, 显示到界面上.
        auto myself = dataCenter->getMyself();
        userAvatar->setIcon(myself->avatar);
        /////////////////////////////////////////////
        /// 获取好友列表
        /////////////////////////////////////////////
        loadFriendList();

        /////////////////////////////////////////////
        /// 获取会话列表
        /////////////////////////////////////////////
        loadSessionList();

        /////////////////////////////////////////////
        /// 获取好友申请列表
        /////////////////////////////////////////////
        loadApplyList();

        // 初始化 websocket
        initWebsocket();
    });
    dataCenter->getMyselfAsync();

    /////////////////////////////////////////////
    /// 处理修改头像
    /////////////////////////////////////////////
    // dataCenter 发出 changeAvatarDone 时，MainWidget 在回调中刷新头像图标。
    connect(dataCenter, &DataCenter::changeAvatarDone, this, [=]()
    {
        UserInfo* myself = dataCenter->getMyself();
        userAvatar->setIcon(myself->avatar);
    });

    /////////////////////////////////////////////
    /// 处理删除好友
    /////////////////////////////////////////////
    // dataCenter 发出 deleteFriendDone 时，MainWidget 在回调中刷新删除好友后的列表。
    connect(dataCenter, &DataCenter::deleteFriendDone, this, [=]()
    {
        // 更新会话列表和好友列表
        this->updateFriendList();
        this->updateChatSessionList();
        LOG() << "删除好友完成";
    });

    // dataCenter 发出 clearCurrentSession 时，MainWidget 在回调中清理右侧当前聊天。
    connect(dataCenter, &DataCenter::clearCurrentSession, this, [=]()
    {
        sessionTitleLabel->setText("");
        messageShowArea->clear();
        dataCenter->setCurrentChatSessionId("");
        LOG() << "清空当前会话完成";
    });

    /////////////////////////////////////////////
    /// 处理添加好友申请
    /////////////////////////////////////////////
    // dataCenter 发出 addFriendApplyDone 时，MainWidget 在回调中提示申请已发出。
    connect(dataCenter, &DataCenter::addFriendApplyDone, this, [=]()
    {
        Toast::showMessage("好友申请已发送");
    });

    /////////////////////////////////////////////
    /// 处理添加好友申请推送数据
    /////////////////////////////////////////////
    // dataCenter 发出 receiveFriendApplyDone 时，MainWidget 在回调中提示收到好友申请并刷新相关列表。
    connect(dataCenter, &DataCenter::receiveFriendApplyDone, this, [=]()
    {
        this->updateApplyList();
        Toast::showMessage("收到新的好友申请");
    });

    /////////////////////////////////////////////
    /// 处理同意好友申请
    /////////////////////////////////////////////
    // dataCenter 发出 acceptFriendApplyDone 时，MainWidget 在回调中提示已同意申请并刷新列表。
    connect(dataCenter, &DataCenter::acceptFriendApplyDone, this, [=]()
    {
        this->updateApplyList();
        this->updateFriendList();
        Toast::showMessage("好友已经添加完成");
    });

    /////////////////////////////////////////////
    /// 处理拒绝好友申请
    /////////////////////////////////////////////
    // dataCenter 发出 rejectFriendApplyDone 时，MainWidget 在回调中提示已拒绝申请并刷新列表。
    connect(dataCenter, &DataCenter::rejectFriendApplyDone, this, [=]()
    {
        // 需要更新好友申请列表. 刚才拒绝的这一项, 是需要删除掉的.
        this->updateApplyList();
        Toast::showMessage("好友申请已经拒绝");
    });

    /////////////////////////////////////////////
    /// 处理好友申请结果的推送数据
    /////////////////////////////////////////////
    // dataCenter 发出 receiveFriendProcessDone 时，MainWidget 在回调中根据 agree 告知对方的决定。
    connect(dataCenter, &DataCenter::receiveFriendProcessDone, this, [=](const QString &nickname, bool agree)
    {
        if (agree)
        {
            // 同意
            this->updateFriendList();
            Toast::showMessage(nickname + " 已经同意了你的好友申请");
        }
        else
        {
            // 拒绝
            Toast::showMessage(nickname + " 已经拒绝了你的好友申请");
        }
    });

    /////////////////////////////////////////////
    /// 处理创建群聊的响应信号
    /////////////////////////////////////////////
    // dataCenter 发出 createGroupChatSessionDone 时，MainWidget 在回调中提示建群请求已提交。
    connect(dataCenter, &DataCenter::createGroupChatSessionDone, this, [=]()
    {
        Toast::showMessage("创建群聊会话请求已经发送!");
    });

    /////////////////////////////////////////////
    /// 处理创建会话的推送数据
    /////////////////////////////////////////////
    // dataCenter 发出 receiveSessionCreateDone 时，MainWidget 在回调中提示收到新的会话并更新列表。
    connect(dataCenter, &DataCenter::receiveSessionCreateDone, this, [=]()
    {
        this->updateChatSessionList();
        // 通知用户, 入群
        Toast::showMessage("您被拉入到新的群聊中!");
    });
}

/// 激活会话标签并加载会话列表。
void MainWidget::switchTabToSession()
{
    // 1. 记录当前切换到了哪个标签页
    activeTab = SESSION_LIST;
    // 2. 调整图标显示情况, 把会话的按钮图标设为 active, 另外两个图标设为 inactive.
    sessionTabBtn->setIcon(QIcon(":/image/session_active.png"));
    friendTabBtn->setIcon(QIcon(":/image/friend_inactive.png"));
    applyTabBtn->setIcon(QIcon(":/image/apply_inactive.png"));
    // 3. 在主窗口的中间部分, 加载出会话列表数据
    this->loadSessionList();
}

/// 激活好友标签并加载好友列表。
void MainWidget::switchTabToFriend()
{
    // 1. 记录当前切换到了哪个标签页
    activeTab = FRIEND_LIST;
    // 2. 调整图标显示情况, 把会话的按钮图标设为 active, 另外两个图标设为 inactive.
    friendTabBtn->setIcon(QIcon(":/image/friend_active.png"));
    sessionTabBtn->setIcon(QIcon(":/image/session_inactive.png"));
    applyTabBtn->setIcon(QIcon(":/image/apply_inactive.png"));
    // 3. 在主窗口的中间部分, 加载出会话列表数据
    this->loadFriendList();
}

/// 激活申请标签并加载待处理申请。
void MainWidget::switchTabToApply()
{
    // 1. 记录当前切换到了哪个标签页
    activeTab = APPLY_LIST;
    // 2. 调整图标显示情况, 把会话的按钮图标设为 active, 另外两个图标设为 inactive.
    applyTabBtn->setIcon(QIcon(":/image/apply_active.png"));
    sessionTabBtn->setIcon(QIcon(":/image/session_inactive.png"));
    friendTabBtn->setIcon(QIcon(":/image/friend_inactive.png"));
    // 3. 在主窗口的中间部分, 加载出会话列表数据
    this->loadApplyList();
}

// 加载会话列表
/// 切换标签时先读本地列表，尚未取得时连接完成信号并向数据中心申请加载。
void MainWidget::loadSessionList()
{
    // 先判定会话列表数据是否在本地 (DataCenter) 中存在. 如果本地存在, 直接构造界面内容.
    // 如果本地不存在, 则从服务器获取数据.
    DataCenter *dataCenter = DataCenter::getInstance();
    if (dataCenter->getChatSessionList() != nullptr)
    {
        // 从内存加载数据显示
        updateChatSessionList();
    }
    else
    {
        // 从网络加载数据
        // dataCenter 发出 getChatSessionListDone 时，MainWidget 执行 updateChatSessionList。
        connect(dataCenter, &DataCenter::getChatSessionListDone, this, &MainWidget::updateChatSessionList, Qt::UniqueConnection);
        dataCenter->getChatSessionListAsync();
    }
}

// 加载好友列表
/// 切换标签时先读本地列表，尚未取得时连接完成信号并向数据中心申请加载。
void MainWidget::loadFriendList()
{
    // 好友列表数据是在 DataCenter 中存储的
    // 首先需要判定 DataCenter 中是否已经有数据了. 如果有数据, 直接加载本地的数据.
    // 如果没有数据, 从服务器获取
    DataCenter *dataCenter = DataCenter::getInstance();
    if (dataCenter->getFriendList() != nullptr)
    {
        // 从内存这个列表中加载数据
        updateFriendList();
    }
    else
    {
        // 通过网络来加载数据
        // dataCenter 发出 getFriendListDone 时，MainWidget 执行 updateFriendList。
        connect(dataCenter, &DataCenter::getFriendListDone, this, &MainWidget::updateFriendList, Qt::UniqueConnection);
        dataCenter->getFriendListAsync();
    }
}

// 加载好友申请列表
/// 切换标签时先读本地列表，尚未取得时连接完成信号并向数据中心申请加载。
void MainWidget::loadApplyList()
{
    // 好友申请列表在 DataCenter 中存储的
    // 首先判定 DataCenter 本地是否已经有数据了. 如果有, 直接加载到界面上.
    // 如果没有则需要从服务器获取
    DataCenter *dataCenter = DataCenter::getInstance();
    if (dataCenter->getApplyList() != nullptr)
    {
        // 本地有数据, 直接加载
        updateApplyList();
    }
    else
    {
        // 本地没有数据, 通过网络加载
        // dataCenter 发出 getApplyListDone 时，MainWidget 执行 updateApplyList。
        connect(dataCenter, &DataCenter::getApplyListDone, this, &MainWidget::updateApplyList, Qt::UniqueConnection);
        dataCenter->getApplyListAsync();
    }
}

/// 取出对应缓存，重新建立中间列表的条目以显示最新数据。
void MainWidget::updateFriendList()
{
    if (activeTab != FRIEND_LIST)
    {
        // 当前的标签页不是好友列表, 就不渲染任何数据到界面上
        return;
    }
    DataCenter *dataCenter = DataCenter::getInstance();
    QList<UserInfo> *friendList = dataCenter->getFriendList();

    // 清空一下之前界面上的数据.
    sessionFriendArea->clear();

    // 遍历好友列表, 添加到界面上
    for (const auto &f : *friendList)
    {
        sessionFriendArea->addItem(FriendItemType, f.userId, f.avatar, f.nickname, f.description);
    }
}

/// 取出对应缓存，重新建立中间列表的条目以显示最新数据。
void MainWidget::updateChatSessionList()
{
    if (activeTab != SESSION_LIST)
    {
        // 当前标签页不是会话列表, 不渲染任何数据到界面上
        return;
    }
    DataCenter *dataCenter = DataCenter::getInstance();
    QList<ChatSessionInfo> *chatSessionList = dataCenter->getChatSessionList();

    sessionFriendArea->clear();

    for (const auto &c : *chatSessionList)
    {
        if (c.lastMessage.messageType == TEXT_TYPE)
        {
            sessionFriendArea->addItem(SessionItemType, c.chatSessionId, c.avatar, c.chatSessionName, c.lastMessage.content);
        }
        else if (c.lastMessage.messageType == IMAGE_TYPE)
        {
            sessionFriendArea->addItem(SessionItemType, c.chatSessionId, c.avatar, c.chatSessionName, "[图片]");
        }
        else if (c.lastMessage.messageType == FILE_TYPE)
        {
            sessionFriendArea->addItem(SessionItemType, c.chatSessionId, c.avatar, c.chatSessionName, "[文件]");
        }
        else if (c.lastMessage.messageType == SPEECH_TYPE)
        {
            sessionFriendArea->addItem(SessionItemType, c.chatSessionId, c.avatar, c.chatSessionName, "[语音]");
        }
        else
        {
            LOG() << "错误的消息类型! messageType=" << c.lastMessage.messageType;
        }
    }
}

/// 取出对应缓存，重新建立中间列表的条目以显示最新数据。
void MainWidget::updateApplyList()
{
    if (activeTab != APPLY_LIST)
    {
        // 当前标签页不是 "好友申请列表", 界面上不做任何渲染
        return;
    }
    DataCenter *dataCenter = DataCenter::getInstance();
    QList<UserInfo> *applyList = dataCenter->getApplyList();

    sessionFriendArea->clear();

    for (const auto &u : *applyList)
    {
        // 直接把这个 UserInfo 对象添加到界面上即可, 不涉及到 PB 和 自己的结构之间的转换.
        // 此处 UserInfo 的 description 不需要填写进来. 好友申请列表中, 不显示用户的签名的 (这个位置被替换成了两个按钮)
        sessionFriendArea->addItem(ApplyItemType, u.userId, u.avatar, u.nickname, "");
    }
}

/// 用户选中聊天后按会话 ID 读缓存，缺少记录时发起异步查询。
void MainWidget::loadRecentMessage(const QString &chatSessionId)
{
    // 也是先判定, 本地内存中是否已经有对应的消息列表数据.
    // 有的话直接显示到界面上. 没有的话从网络获取.
    DataCenter *dataCenter = DataCenter::getInstance();

    if (dataCenter->getRecentMessageList(chatSessionId) != nullptr)
    {
        // 拿着本地数据更新界面
        updateRecentMessage(chatSessionId);
    }
    else
    {
        // 本地没有数据, 从网络加载
        // dataCenter 发出 getRecentMessageListDone 时，MainWidget 执行 updateRecentMessage。
        connect(dataCenter, &DataCenter::getRecentMessageListDone, this, &MainWidget::updateRecentMessage, Qt::UniqueConnection);
        dataCenter->getRecentMessageListAsync(chatSessionId, true);
    }
}

/// 用指定会话的最近记录重建消息区，更新选中的会话 ID 并滚动到末尾。
void MainWidget::updateRecentMessage(const QString &chatSessionId)
{
    // 1. 拿到该会话的最近消息列表
    DataCenter *dataCenter = DataCenter::getInstance();
    auto *recentMessageList = dataCenter->getRecentMessageList(chatSessionId);

    // 2. 清空原有界面上显示的消息列表
    messageShowArea->clear();

    // 3. 根据当前拿到的消息列表, 显示到界面上
    //    此处把数据显示到界面上, 可以使用头插, 也可以使用尾插.
    //    这里打算使用头插的方式来进行实现.
    //    主要因为消息列表来说, 用户首先看到的, 应该是 "最近" 的消息, 也就是 "末尾" 的消息.
    for (int i = recentMessageList->size() - 1; i >= 0; --i)
    {
        const Message &message = recentMessageList->at(i);
        bool isLeft = message.sender.userId != dataCenter->getMyself()->userId;
        // 逐条在头部插入与这里的遍历方向相配合，使屏幕上的消息按聊天顺序排列。
        messageShowArea->addFrontMessage(isLeft, message);
    }

    // 4. 设置会话标题
    ChatSessionInfo *chatSessionInfo = dataCenter->findChatSessionById(chatSessionId);
    if (chatSessionInfo != nullptr)
    {
        // 把会话名称显示到界面上.
        sessionTitleLabel->setText(chatSessionInfo->chatSessionName);
    }

    // 5. 保存当前选中的会话是哪个.
    dataCenter->setCurrentChatSessionId(chatSessionId);

    // 6. 自动把滚动条, 滚动到末尾
    messageShowArea->scrollToEnd();
}

/// 从好友入口按用户 ID 找对应聊天，置顶后模拟选中该会话条目。
void MainWidget::switchSession(const QString &userId)
{
    // 1. 在会话列表中, 先找到对应的会话元素
    DataCenter *dataCenter = DataCenter::getInstance();
    ChatSessionInfo *chatSessionInfo = dataCenter->findChatSessionByUserId(userId);
    if (chatSessionInfo == nullptr)
    {
        // 正常来说, 每个好友, 都会有一个对应的会话(哪怕从来没说过话).
        // 添加好友的时候, 就创建出来的会话.
        LOG() << "[严重错误] 当前选中的好友, 对应的会话不存在!";
        return;
    }

    // 2. 把选中的会话置顶, 把这个会话信息放到整个会话列表的第一个位置.
    //    后续在界面显示的时候, 就是按照列表的顺序, 从前往后显示的.
    dataCenter->topChatSessionInfo(*chatSessionInfo);

    // 3. 切换到会话列表标签页
    switchTabToSession();

    // 4. 加载这个会话对应的历史消息. 刚刚做了一个 "置顶操作" , 被选中的好友对应的会话, 在会话列表的最前头, 也就是 0 号下标.
    sessionFriendArea->clickItem(0);
}

/// 返回主窗口持有的消息展示区，编辑区借此添加左右两侧的消息。
MessageShowArea *MainWidget::getMessageShowArea()
{
    return messageShowArea;
}