# 1.添加cmake版本说明
cmake_minimum_required(VERSION 3.5)

# 2.声明工程名称
project(user_server)
set(target "user_server")

# 3.检测并生成proto框架代码
# 1.添加所需的proto映射代码文件名称
set(proto_path ${CMAKE_CURRENT_SOURCE_DIR}/../proto)
set(proto_files base.proto file.proto user.proto)

# 2.检测框架代码文件是否已经生成
set(proto_hxx "")
set(proto_cxx "")
set(proto_srcs "")

foreach(proto_file IN LISTS proto_files)
    # 3.定义生成指令 -- 根据依赖在构建项目前先生成框架代码
    string(REPLACE ".proto" ".pb.cc" proto_cc "${proto_file}")
    string(REPLACE ".proto" ".pb.h" proto_h "${proto_file}")

    add_custom_command(
        PRE_BUILD
        COMMAND protoc
        ARGS --cpp_out=${CMAKE_CURRENT_BINARY_DIR} -I${proto_path} ${proto_path}/${proto_file}
        DEPENDS "${proto_path}/${proto_file}"
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/${proto_cc}
        COMMENT "生成Protobuf框架代码文件: ${CMAKE_CURRENT_BINARY_DIR}/${proto_cc}"
        VERBATIM
    )

    # 4.将所有生成的框架源码文件名称保存起来
    list(APPEND proto_srcs ${CMAKE_CURRENT_BINARY_DIR}/${proto_cc})
endforeach()

# 1.添加所需的odb映射代码文件名称
set(odb_path ${CMAKE_CURRENT_SOURCE_DIR}/../odb)
set(odb_files "${odb_path}/user.hxx")

# 2.检测框架代码文件是否已经生成
set(odb_hxx "")
set(odb_cxx "")
set(odb_srcs "")

foreach(odb_file IN LISTS odb_files)
    # 3.定义生成指令 -- 根据依赖在构建项目前先生成框架代码
    string(REPLACE ".hxx" "-odb.hxx" odb_hxx "${odb_file}")
    string(REPLACE ".hxx" "-odb.cxx" odb_cxx "${odb_file}")

    add_custom_command(
        COMMAND odb
        ARGS -d mysql --std c++11 --generate-query --generate-schema --profile boost/date-time --output-dir ${odb_path} ${odb_file}
        DEPENDS ${odb_file}
        OUTPUT ${odb_cxx} ${odb_hxx}
        COMMENT "生成ODB框架代码文件: ${odb_cxx}"
        VERBATIM
    )

    # 4.将所有生成的框架源码文件名称保存起来
    list(APPEND odb_srcs ${odb_cxx})
endforeach()

# 4.获取源码目录下的所有源码文件
set(src_files "")
aux_source_directory("${CMAKE_CURRENT_SOURCE_DIR}/source" src_files)

# 5.声明目标及依赖
link_directories(${CMAKE_CURRENT_SOURCE_DIR}/../third/lib)
add_executable(user_server ${src_files} ${proto_srcs} ${odb_srcs})

set(test_client "user_client")
set(test_files "")
aux_source_directory(${CMAKE_CURRENT_SOURCE_DIR}/test test_files)
add_executable(${test_client} ${test_files} ${proto_srcs})

# 6.设置头文件默认搜索路径
include_directories(${CMAKE_CURRENT_BINARY_DIR})
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../common)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../third/include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../odb)

# 7.设置所需要连接的库
target_link_libraries(${target} -lgflags -lspdlog -lbrpc
    -lfmt -lssl -lcrypto
    -lprotobuf -lleveldb -ljsoncpp -lcurl
    -lodb-mysql -lodb-boost -lodb
    -lelasticlient -lcpr -lredis++ -lhiredis
    -lalibabacloud_dypnsapi_20170525 -lalibabacloud_open_api_v2
    -lalibabacloud_credentials -ldarabonba_core
    -letcd-cpp-api -lcpprest)

target_link_libraries(${test_client} -lgflags -lspdlog -lbrpc -lfmt -lssl -lcrypto -lprotobuf -lleveldb -ljsoncpp -lcurl -letcd-cpp-api -lcpprest -lgtest)

# 8.设置安装路径
INSTALL(TARGETS ${target} RUNTIME DESTINATION bin)
