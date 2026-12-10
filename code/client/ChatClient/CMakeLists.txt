cmake_minimum_required(VERSION 3.19)
project(ChatClient LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Network WebSockets Protobuf Multimedia)

qt_standard_project_setup()

qt_add_executable(ChatClient
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwidget.cpp
    mainwidget.h
    model/data.h
    sessionfriendarea.h sessionfriendarea.cpp
    messageshowarea.h messageshowarea.cpp
    messageeditarea.h messageeditarea.cpp
    selfinfowidget.h selfinfowidget.cpp
    userinfowidget.h userinfowidget.cpp
    sessiondetailwidget.h sessiondetailwidget.cpp
    choosefrienddialog.h choosefrienddialog.cpp
    groupsessiondetailwidget.h groupsessiondetailwidget.cpp
    addfrienddialog.h addfrienddialog.cpp
    historymessagewidget.h historymessagewidget.cpp
    loginwidget.h loginwidget.cpp
    phoneloginwidget.h phoneloginwidget.cpp
    toast.h toast.cpp
    verifycodewidget.h
    verifycodewidget.cpp
    model/datacenter.h
    model/datacenter.cpp
    network/NetClient.h
    network/NetClient.cpp
    debug.h
    soundrecorder.h
    soundrecorder.cpp

)
# 获取所有 proto 文件
file(GLOB PB_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/proto/*.proto"
)

# 生成 Protobuf C++ 代码
qt_add_protobuf(ChatClient PROTO_FILES ${PB_FILES})

set_target_properties(ChatClient PROPERTIES AUTORCC ON)

target_sources(ChatClient
    PRIVATE
        resources.qrc
)

target_link_libraries(ChatClient
    PRIVATE
        Qt6::Core
        Qt6::Widgets
        Qt6::Network
        Qt6::WebSockets
        Qt6::Protobuf
        Qt6::Multimedia
)

install(TARGETS ChatClient
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET ChatClient
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
