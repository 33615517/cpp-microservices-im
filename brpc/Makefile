CXX := g++
CPPFLAGS += -I. $(shell pkg-config --cflags brpc)
CXXFLAGS += -std=c++17 -pthread
LDLIBS += $(shell pkg-config --libs --static brpc)

.PHONY: all clean

all: server client

server: server.cc main.pb.cc main.pb.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) server.cc main.pb.cc -o $@ $(LDFLAGS) $(LDLIBS)

client: client.cc main.pb.cc main.pb.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) client.cc main.pb.cc -o $@ $(LDFLAGS) $(LDLIBS)

# 清理可执行文件，保留源码和 Protobuf 生成文件。
clean:
	$(RM) server client
