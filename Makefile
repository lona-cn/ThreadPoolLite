# ThreadPoolLite Makefile
# 支持 macOS、Linux 和 Windows (使用 MinGW 或 Cygwin)

# 项目信息
PROJECT_NAME = ThreadPoolLite
HEADER_FILE = ThreadPool.hpp

# 编译器设置
CXX = g++
CXXFLAGS = -std=c++23 -Wall -Wextra

# 安装路径 (可通过 PREFIX 环境变量或命令行参数覆盖)
PREFIX ?= /usr/local

# 根据操作系统设置不同的路径分隔符和命令
ifeq ($(OS),Windows_NT)
    # Windows 环境 (MinGW 或 Cygwin)
    MKDIR = mkdir -p
    CP = cp
    RM = rm -f
    INCLUDE_DIR = $(PREFIX)/include
    SEP = /
else
    # Linux/macOS 环境
    MKDIR = mkdir -p
    CP = cp
    RM = rm -f
    INCLUDE_DIR = $(PREFIX)/include
    SEP = /
    # 检测是否为 macOS
    UNAME_S := $(shell uname -s)
    ifeq ($(UNAME_S),Darwin)
        # macOS 特定设置
        CXXFLAGS += -mmacosx-version-min=13.0  # 需要支持 C++23 的 macOS 版本
    endif
endif

# 目标定义
.PHONY: all clean install uninstall help

# 默认目标
all:
	@echo "$(PROJECT_NAME) 是一个仅头文件的库，无需编译。使用 'make install' 安装。"

# 安装目标
install:
	@echo "正在安装 $(PROJECT_NAME) 到 $(INCLUDE_DIR)$(SEP)$(PROJECT_NAME)"
	@$(MKDIR) "$(INCLUDE_DIR)$(SEP)$(PROJECT_NAME)"
	@$(CP) "$(HEADER_FILE)" "$(INCLUDE_DIR)$(SEP)$(PROJECT_NAME)$(SEP)"
	@echo "安装完成。"

# 卸载目标
uninstall:
	@echo "正在卸载 $(PROJECT_NAME) 从 $(INCLUDE_DIR)$(SEP)$(PROJECT_NAME)"
	@$(RM) "$(INCLUDE_DIR)$(SEP)$(PROJECT_NAME)$(SEP)$(HEADER_FILE)"
	@-rmdir "$(INCLUDE_DIR)$(SEP)$(PROJECT_NAME)" 2>/dev/null || true
	@echo "卸载完成。"

# 清理目标 (对于头文件库主要是一个占位符)
clean:
	@echo "没有可清理的编译文件，$(PROJECT_NAME) 是一个仅头文件的库。"

# 帮助信息
help:
	@echo "$(PROJECT_NAME) Makefile 帮助信息:"
	@echo "  make                - 显示此项目是仅头文件库的信息"
	@echo "  make install        - 安装头文件到默认位置 ($(PREFIX)/include)"
	@echo "  make install PREFIX=/path/to/install - 安装到指定位置"
	@echo "  make uninstall      - 从默认位置卸载头文件"
	@echo "  make uninstall PREFIX=/path/to/install - 从指定位置卸载"
	@echo "  make clean          - 清理 (对于头文件库无实际操作)"
	@echo "  make help           - 显示此帮助信息"

# 版本信息目标
version:
	@echo "$(PROJECT_NAME) - C++23 Thread Pool 实现"