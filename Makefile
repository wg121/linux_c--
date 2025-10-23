# Makefile for Random Number Generator and Validator

CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
TARGET = random_generator
SOURCE = random_number_generator.cpp

# 默认目标
all: $(TARGET)

# 编译目标
$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)

# 运行程序
run: $(TARGET)
	./$(TARGET)

# 清理生成的文件
clean:
	rm -f $(TARGET)

# 调试版本
debug: CXXFLAGS += -g -DDEBUG
debug: $(TARGET)

# 安装依赖（如果需要）
install-deps:
	@echo "确保已安装 g++ 编译器"
	@which g++ || echo "请安装 g++ 编译器"

# 帮助信息
help:
	@echo "可用的目标:"
	@echo "  all        - 编译程序 (默认)"
	@echo "  run        - 编译并运行程序"
	@echo "  clean      - 清理生成的文件"
	@echo "  debug      - 编译调试版本"
	@echo "  install-deps - 检查依赖"
	@echo "  help       - 显示此帮助信息"

.PHONY: all run clean debug install-deps help