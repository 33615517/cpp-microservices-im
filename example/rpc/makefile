all:discovery registry
discovery : discovery.cc main.pb.cc
	g++ -g -std=c++17 -I. -pthread $^ -o $@ -lspdlog -lfmt -lgflags -letcd-cpp-api -lcpprest -lbrpc -lprotoc -lleveldb -lprotobuf -lssl -lcrypto -lz -ldl -lrt
registry : registry.cc main.pb.cc
	g++ -g -std=c++17 -I. -pthread $^ -o $@ -lspdlog -lfmt -lgflags -letcd-cpp-api -lcpprest -lbrpc -lprotoc -lleveldb -lprotobuf -lssl -lcrypto -lz -ldl -lrt
