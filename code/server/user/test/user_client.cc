#include "etcd.hpp"
#include "channel.hpp"
#include "utils.hpp"
#include <gflags/gflags.h>
#include <gtest/gtest.h>
#include <thread>
#include "user.pb.h"
#include "base.pb.h"
DEFINE_bool(run_mode, false, "程序的运行模式，false-调试； true-发布；");
DEFINE_string(log_file, "", "发布模式下，用于指定日志的输出文件");
DEFINE_int32(log_level, 0, "发布模式下，用于指定日志输出等级");

DEFINE_string(etcd_host, "http://127.0.0.1:2379", "服务注册中心地址");
DEFINE_string(base_service, "/service", "服务监控根目录");
DEFINE_string(user_service, "/service/user_service", "服务监控根目录");

xingguichutu_im::ServiceManager::ptr _user_channels;

xingguichutu_im::UserInfo user_info;

std::string login_ssid;
std::string new_nickname = "亲爱的猪妈妈";

TEST(用户子服务测试, 用户注册测试)
{

    auto channel = _user_channels->choose(FLAGS_user_service); // 获取通信信道
    ASSERT_TRUE(channel);

    xingguichutu_im::UserRegisterReq req;
    req.set_request_id(xingguichutu_im::uuid());
    req.set_nickname(user_info.nickname());
    req.set_password("11111");
    xingguichutu_im::UserRegisterRsp rsp;
    brpc::Controller cntl;
    xingguichutu_im::UserService_Stub stub(channel.get());
    stub.UserRegister(&cntl, &req, &rsp, nullptr);
    ASSERT_FALSE(cntl.Failed());
    ASSERT_TRUE(rsp.success());
    // login_ssid = rsp.login_session_id();
}
TEST(用户子服务测试, 用户登陆测试)
{

    auto channel = _user_channels->choose(FLAGS_user_service); // 获取通信信道
    ASSERT_TRUE(channel);

    xingguichutu_im::UserLoginReq req;
    req.set_request_id(xingguichutu_im::uuid());
    req.set_nickname(user_info.nickname());
    req.set_password("11111");
    xingguichutu_im::UserLoginRsp rsp;
    brpc::Controller cntl;
    xingguichutu_im::UserService_Stub stub(channel.get());
    stub.UserLogin(&cntl, &req, &rsp, nullptr);
    ASSERT_FALSE(cntl.Failed());
    ASSERT_TRUE(rsp.success());
    login_ssid = rsp.login_session_id();
}
TEST(用户子服务测试, 用户头像设置测试)
{

    auto channel = _user_channels->choose(FLAGS_user_service); // 获取通信信道
    ASSERT_TRUE(channel);

    xingguichutu_im::SetUserAvatarReq req;
    req.set_request_id(xingguichutu_im::uuid());
    req.set_user_id(user_info.user_id());
    req.set_session_id(login_ssid);
    // req.set_avatar(user_info.avatar());
    std::string avatar_data;
    ASSERT_TRUE(xingguichutu_im::readFile("./avatar.jpg", avatar_data))
        << "读取头像文件失败";
    ASSERT_FALSE(avatar_data.empty());

    req.set_avatar(avatar_data);
    xingguichutu_im::SetUserAvatarRsp rsp;
    brpc::Controller cntl;
    xingguichutu_im::UserService_Stub stub(channel.get());
    stub.SetUserAvatar(&cntl, &req, &rsp, nullptr);
    ASSERT_FALSE(cntl.Failed());
    ASSERT_TRUE(rsp.success());
}
TEST(用户子服务测试, 用户签名设置测试)
{
    auto channel = _user_channels->choose(FLAGS_user_service); // 获取通信信道
    ASSERT_TRUE(channel);

    xingguichutu_im::SetUserDescriptionReq req;
    req.set_request_id(xingguichutu_im::uuid());
    req.set_user_id(user_info.user_id());
    req.set_session_id(login_ssid);
    req.set_description(user_info.description());
    xingguichutu_im::SetUserDescriptionRsp rsp;
    brpc::Controller cntl;
    xingguichutu_im::UserService_Stub stub(channel.get());
    stub.SetUserDescription(&cntl, &req, &rsp, nullptr);
    ASSERT_FALSE(cntl.Failed());
    ASSERT_TRUE(rsp.success());
}
TEST(用户子服务测试, 用户昵称设置测试)
{
    auto channel = _user_channels->choose(FLAGS_user_service); // 获取通信信道
    ASSERT_TRUE(channel);

    xingguichutu_im::SetUserNicknameReq req;
    req.set_request_id(xingguichutu_im::uuid());
    req.set_user_id(user_info.user_id());
    req.set_session_id(login_ssid);
    req.set_nickname(user_info.nickname());
    xingguichutu_im::SetUserNicknameRsp rsp;
    brpc::Controller cntl;
    xingguichutu_im::UserService_Stub stub(channel.get());
    stub.SetUserNickname(&cntl, &req, &rsp, nullptr);
    ASSERT_FALSE(cntl.Failed());
    ASSERT_TRUE(rsp.success());
}
TEST(用户子服务测试, 用户信息获取测试)
{
    auto channel = _user_channels->choose(FLAGS_user_service); // 获取通信信道
    ASSERT_TRUE(channel);

    xingguichutu_im::GetUserInfoReq req;
    req.set_request_id(xingguichutu_im::uuid());
    req.set_user_id(user_info.user_id());
    req.set_session_id(login_ssid);
    xingguichutu_im::GetUserInfoRsp rsp;
    brpc::Controller cntl;
    xingguichutu_im::UserService_Stub stub(channel.get());
    stub.GetUserInfo(&cntl, &req, &rsp, nullptr);
    ASSERT_FALSE(cntl.Failed());
    ASSERT_TRUE(rsp.success());
    ASSERT_EQ(user_info.user_id(), rsp.user_info().user_id());
    ASSERT_EQ("洛天依宝宝", rsp.user_info().nickname());
    ASSERT_EQ(user_info.description(), rsp.user_info().description());
    ASSERT_EQ("13800000002", rsp.user_info().phone());
    std::string expected_avatar;
    ASSERT_TRUE(xingguichutu_im::readFile("./avatar.jpg", expected_avatar))
        << "读取预期头像失败";

    ASSERT_EQ(expected_avatar, rsp.user_info().avatar());
}

void set_user_avatar(const std::string &uid, const std::string &avatar)
{
    auto channel = _user_channels->choose(FLAGS_user_service); // 获取通信信道
    ASSERT_TRUE(channel);
    xingguichutu_im::SetUserAvatarReq req;
    req.set_request_id(xingguichutu_im::uuid());
    req.set_user_id(uid);
    req.set_session_id(login_ssid);
    req.set_avatar(avatar);
    xingguichutu_im::SetUserAvatarRsp rsp;
    brpc::Controller cntl;
    xingguichutu_im::UserService_Stub stub(channel.get());
    stub.SetUserAvatar(&cntl, &req, &rsp, nullptr);
    ASSERT_FALSE(cntl.Failed());
    ASSERT_TRUE(rsp.success());
}

TEST(用户子服务测试, 批量用户信息获取测试)
{
    set_user_avatar("用户ID1", "小猪佩奇的头像数据");
    set_user_avatar("用户ID2", "小猪乔治的头像数据");
    auto channel = _user_channels->choose(FLAGS_user_service); // 获取通信信道
    ASSERT_TRUE(channel);

    xingguichutu_im::GetMultiUserInfoReq req;
    req.set_request_id(xingguichutu_im::uuid());
    req.add_users_id("用户ID1");
    req.add_users_id("用户ID2");
   // req.add_users_id("ee55-9043bfd7-0001");
    xingguichutu_im::GetMultiUserInfoRsp rsp;
    brpc::Controller cntl;
    xingguichutu_im::UserService_Stub stub(channel.get());
    stub.GetMultiUserInfo(&cntl, &req, &rsp, nullptr);
    ASSERT_FALSE(cntl.Failed());
    ASSERT_TRUE(rsp.success());
    auto users_map = rsp.mutable_users_info();
    // xingguichutu_im::UserInfo fuser = (*users_map)["ee55-9043bfd7-0001"];
    // ASSERT_EQ(fuser.user_id(), "ee55-9043bfd7-0001");
    // ASSERT_EQ(fuser.nickname(), "猪爸爸");
    // ASSERT_EQ(fuser.description(), "");
    // ASSERT_EQ(fuser.phone(), "");
    // ASSERT_EQ(fuser.avatar(), "");

    xingguichutu_im::UserInfo puser = (*users_map)["用户ID1"];
    ASSERT_EQ(puser.user_id(), "用户ID1");
    ASSERT_EQ(puser.nickname(), "小猪佩奇");
    ASSERT_EQ(puser.description(), "这是一只小猪");
    ASSERT_EQ(puser.phone(), "手机号1");
    ASSERT_EQ(puser.avatar(), "小猪佩奇的头像数据");

    xingguichutu_im::UserInfo quser = (*users_map)["用户ID2"];
    ASSERT_EQ(quser.user_id(), "用户ID2");
    ASSERT_EQ(quser.nickname(), "小猪乔治");
    ASSERT_EQ(quser.description(), "这是一只小小猪");
    ASSERT_EQ(quser.phone(), "手机号2");
    ASSERT_EQ(quser.avatar(), "小猪乔治的头像数据");
}

std::string code_id;
void get_code()
{
    auto channel = _user_channels->choose(FLAGS_user_service); // 获取通信信道
    ASSERT_TRUE(channel);

    xingguichutu_im::PhoneVerifyCodeReq req;
    req.set_request_id(xingguichutu_im::uuid());
    req.set_phone_number(user_info.phone());
    xingguichutu_im::PhoneVerifyCodeRsp rsp;
    brpc::Controller cntl;
    xingguichutu_im::UserService_Stub stub(channel.get());
    stub.GetPhoneVerifyCode(&cntl, &req, &rsp, nullptr);
    ASSERT_FALSE(cntl.Failed());
    ASSERT_TRUE(rsp.success());
    code_id = rsp.verify_code_id();
}

TEST(用户子服务测试, 手机号注册) {
    get_code();
    auto channel = _user_channels->choose(FLAGS_user_service);//获取通信信道
    ASSERT_TRUE(channel);

    xingguichutu_im::PhoneRegisterReq req;
    req.set_request_id(xingguichutu_im::uuid());
    req.set_phone_number(user_info.phone());
    req.set_verify_code_id(code_id);
    std::cout << "手机号注册，输入验证码：" << std::endl;
    std::string code;
    std::cin >> code;
    req.set_verify_code(code);
    xingguichutu_im::PhoneRegisterRsp rsp;
    brpc::Controller cntl;
    xingguichutu_im::UserService_Stub stub(channel.get());
    stub.PhoneRegister(&cntl, &req, &rsp, nullptr);
    ASSERT_FALSE(cntl.Failed());
    ASSERT_TRUE(rsp.success());
}
TEST(用户子服务测试, 手机号登录)
{
    std::this_thread::sleep_for(std::chrono::seconds(3));
    get_code();
    auto channel = _user_channels->choose(FLAGS_user_service); // 获取通信信道
    ASSERT_TRUE(channel);

    xingguichutu_im::PhoneLoginReq req;
    req.set_request_id(xingguichutu_im::uuid());
    req.set_phone_number(user_info.phone());
    req.set_verify_code_id(code_id);
    std::cout << "手机号登录，输入验证码：" << std::endl;
    std::string code;
    std::cin >> code;
    req.set_verify_code(code);
    xingguichutu_im::PhoneLoginRsp rsp;
    brpc::Controller cntl;
    xingguichutu_im::UserService_Stub stub(channel.get());
    stub.PhoneLogin(&cntl, &req, &rsp, nullptr);
    ASSERT_FALSE(cntl.Failed());
    ASSERT_TRUE(rsp.success());
    std::cout << "手机登录会话ID：" << rsp.login_session_id() << std::endl;
}
TEST(用户子服务测试, 手机号设置)
{
    std::this_thread::sleep_for(std::chrono::seconds(10));
    get_code();
    auto channel = _user_channels->choose(FLAGS_user_service); // 获取通信信道
    ASSERT_TRUE(channel);

    xingguichutu_im::SetUserPhoneNumberReq req;
    req.set_request_id(xingguichutu_im::uuid());
    std::cout << "手机号设置时，输入用户ID：" << std::endl;
    std::string user_id;
    std::cin >> user_id;
    req.set_user_id(user_id);
    req.set_phone_number("13800000002");
    req.set_phone_verify_code_id(code_id);
    std::cout << "手机号设置时，输入验证码：" << std::endl;
    std::string code;
    std::cin >> code;
    req.set_phone_verify_code(code);
    xingguichutu_im::SetUserPhoneNumberRsp rsp;
    brpc::Controller cntl;
    xingguichutu_im::UserService_Stub stub(channel.get());
    stub.SetUserPhoneNumber(&cntl, &req, &rsp, nullptr);
    ASSERT_FALSE(cntl.Failed());
    ASSERT_TRUE(rsp.success());
}

int main(int argc, char *argv[])
{

    testing::InitGoogleTest(&argc, argv);
    google::ParseCommandLineFlags(&argc, &argv, true);
    xingguichutu_im::init_logger(FLAGS_run_mode, FLAGS_log_file, FLAGS_log_level);

    // 1. 先构造Rpc信道管理对象
    _user_channels = std::make_shared<xingguichutu_im::ServiceManager>();
    _user_channels->declared(FLAGS_user_service);
    auto put_cb = std::bind(&xingguichutu_im::ServiceManager::onServiceOnline, _user_channels.get(), std::placeholders::_1, std::placeholders::_2);
    auto del_cb = std::bind(&xingguichutu_im::ServiceManager::onServiceOffline, _user_channels.get(), std::placeholders::_1, std::placeholders::_2);

    // 2. 构造服务发现对象
    xingguichutu_im::Discovery::ptr dclient = std::make_shared<xingguichutu_im::Discovery>(
        FLAGS_etcd_host,
        FLAGS_base_service,
        put_cb,
        del_cb);

    // 3. 通过Rpc信道管理对象，获取提供echo服务的信道
    auto channel = _user_channels->choose(FLAGS_user_service);
    if (!channel)
    {
        return -1;
    }

    user_info.set_nickname("洛天依宝宝");
    user_info.set_user_id("2s56-54251sd8c-5111");
    user_info.set_description("天依");
    user_info.set_phone("13800000002");
    user_info.set_avatar("lty");

    LOG_DEBUG("开始测试！");
    return RUN_ALL_TESTS();
}
