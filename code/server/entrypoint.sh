#!/bin/bash

#./entrypoint.sh -h 127.0.0.1 -p 3306,2379,6379 -c '/im/bin/file_server -flagfile=./xx.conf'

# 1. 编写一个端口探测函数，端口连接不上则循环等待
# wait_for 127.0.0.1 3306
wait_for() {
    while ! nc -z -w 2 "$1" "$2"
    do
        echo "$1:$2 端口连接失败，休眠等待！";
        sleep 1;
    done
    echo "$1:$2 检测成功！";
}
# 2. 对脚本运行参数进行解析，获取到ip，port，command
declare ip
declare ports
declare command
while getopts "h:p:c:" arg
do
    case $arg in
        h)
            ip=$OPTARG;;
        p)
            ports=$OPTARG;;
        c)
            command=$OPTARG;;
    esac
done
# 3. 依赖可指定为 host:port，单独的端口使用 -h 的地址。
IFS=, read -r -a dependencies <<< "$ports"
for endpoint in "${dependencies[@]}"; do
    case "$endpoint" in
        *:*) wait_for "${endpoint%:*}" "${endpoint##*:}" ;;
        *)   wait_for "$ip" "$endpoint" ;;
    esac
done
# 4. 执行command
#  eval 对一个字符串进行二次检测，将其当作命令进行执行
eval "$command"
