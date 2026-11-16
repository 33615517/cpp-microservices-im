CXX ?= g++
THIRD_DIR := $(abspath ../../../code/server/third)
TARGET ?= main
CPPFLAGS += -isystem $(THIRD_DIR)/include
CXXFLAGS += -std=c++17
LDFLAGS += -L$(THIRD_DIR)/lib -Wl,-rpath,'$$ORIGIN/../../../code/server/third/lib'
LDLIBS += -lalibabacloud_dypnsapi_20170525 -lalibabacloud_open_api_v2 -lalibabacloud_credentials -ldarabonba_core

.PHONY: all clean
all: $(TARGET)

$(TARGET): main.cc ../../../code/server/common/dms.hpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@ $(LDFLAGS) $(LDLIBS)

clean:
	$(RM) $(TARGET)
