#include "../../../code/server/common/dms.hpp"
#include<iostream>
int main()
{
    xingguichutu_im::DMSClient dms;

    // 发送验证码
    dms.sendCode("18567581539");
    string s;cin>>s;
    // 核验验证码
    dms.verifyCode("18567581539", s);

    return 0;
}
