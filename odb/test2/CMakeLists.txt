# 1.添加cmake版本说明
cmake_minimum_required(VERSION 3.5)

# 2.声明工程名称
project(odb-test)

# 3.检测并生成ODB框架代码
# 1.添加所需的odb映射代码文件名称
set(odb_path ${CMAKE_CURRENT_SOURCE_DIR}/entity)
set(odb_files ${odb_path}/student.hxx)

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
add_executable(main ${src_files} ${odb_srcs})

# 6.设置头文件默认搜索路径
include_directories(${odb_path})
include_directories(${CMAKE_CURRENT_BINARY_DIR})

# 7.设置所需要连接的库
target_link_libraries(main -lodb-mysql -lodb-boost -lodb -lgflags)
