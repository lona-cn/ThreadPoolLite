# ThreadPoolLite

**语言:** [English](README.md) | [简体中文](README-zh.md) | [العربية](README-ar.md)

一个现代的C++23线程池实现，衍生自[https://github.com/progschj/ThreadPool](https://github.com/progschj/ThreadPool)。

## 概述

ThreadPoolLite是一个轻量级高效的线程池实现，使用C++23编写。它提供了一个简单的接口来管理一组工作线程，这些线程可以异步执行任务。该实现利用了现代C++特性来提高性能、安全性和可用性。

## 特性

- **C++23兼容**：利用最新的C++23特性，如`std::jthread`、`std::move_only_function`和`std::expected`
- **自动资源管理**：工作线程使用`std::jthread`在析构时自动join
- **类型安全的任务提交**：支持任何可调用对象，具有完美转发和类型推导功能
- **基于Future的结果检索**：任务返回`std::future`对象用于异步结果获取
- **错误处理**：使用`std::expected`正确处理任务提交过程中的错误
- **优雅关闭**：支持线程池的正确关闭，包括任务完成
- **线程安全**：所有操作都通过适当的同步机制保证线程安全

## 使用方法

### 基本示例

```cpp
#include "ThreadPool.hpp"
#include <iostream>

int main() {
    // 创建一个包含4个工作线程的线程池
    ThreadPool pool(4);
    
    // 提交一个任务并获取future
    auto result = pool.enqueue([](int value) { return value * 2; }, 42);
    
    // 等待结果并打印
    if (result) {
        std::cout << "结果: " << result->get() << std::endl;  // 输出: 结果: 84
    } else {
        std::cerr << "错误: " << result.error() << std::endl;
    }
    
    return 0;
}
```

### 多任务示例

```cpp
#include "ThreadPool.hpp"
#include <vector>
#include <future>

int main() {
    ThreadPool pool(8);  // 创建一个包含8个线程的池
    std::vector<std::future<int>> results;
    
    // 提交多个任务
    for (int i = 0; i < 10; ++i) {
        auto result = pool.enqueue([i]() {
            // 模拟一些工作
            std::this_thread::sleep_for(std::chrono::seconds(1));
            return i * i;
        });
        
        if (result) {
            results.push_back(std::move(*result));
        }
    }
    
    // 收集结果
    for (auto& result : results) {
        std::cout << "结果: " << result.get() << std::endl;
    }
    
    return 0;
}
```

## 核心实现原理

### 线程管理

线程池管理一组工作线程（`std::jthread`），这些线程持续等待任务执行。当提交任务时，它会被添加到队列中，然后一个工作线程会取出并执行它。

### 任务队列

任务存储在`std::move_only_function<void()>`类型的队列中，这允许高效存储任何可移动但不可复制的可调用对象。

### 同步机制

该实现使用互斥锁（`std::mutex`）和条件变量（`std::condition_variable_any`）来确保对任务队列的线程安全访问，并在有新任务可用时通知工作线程。

### 优雅关闭

当线程池关闭或销毁时，它会通知所有工作线程，并等待它们完成当前任务后再退出。

## API参考

### ThreadPool类

#### 构造函数

```cpp
explicit ThreadPool(std::size_t thread_count = std::jthread::hardware_concurrency());
```
- **参数**：`thread_count` - 要创建的工作线程数（默认为硬件线程数）
- **描述**：创建一个具有指定工作线程数的新线程池

#### 方法

```cpp
template <typename F, typename... Args>
auto enqueue(F&& f, Args&&... args) -> std::expected<std::future<std::invoke_result_t<F, Args...>>, std::string>;
```
- **参数**：`f` - 要执行的可调用对象，`args` - 传递给可调用对象的参数
- **返回值**：一个`std::expected`，包含任务结果的`std::future`或错误消息
- **描述**：向线程池提交一个任务以执行

```cpp
void shutdown();
```
- **描述**：启动线程池的关闭过程，停止接受新任务并通知所有工作线程

#### 析构函数

```cpp
~ThreadPool();
```
- **描述**：销毁线程池，自动调用`shutdown()`并join所有工作线程

## 要求

- 兼容C++23的编译器（GCC 13+、Clang 16+、MSVC 2022+）
- 支持C++23的标准C++库

## 构建系统

ThreadPoolLite支持多种构建系统，以便轻松集成到各种项目中。

### 使用Makefile

项目包含一个支持macOS、Linux和Windows平台的Makefile。

#### 基本命令

```bash
# 构建示例
make

# 安装库（默认：/usr/local/include/ThreadPoolLite）
make install

# 安装到自定义位置
make install PREFIX=/path/to/custom/location

# 卸载
make uninstall

# 清理构建文件
make clean

# 显示帮助信息
make help
```

### 使用CMake

项目提供了CMake支持，用于跨平台构建和集成。

#### 基本用法

```bash
# 创建并进入构建目录
mkdir build && cd build

# 配置（可选构建示例）
cmake .. -DBUILD_EXAMPLE=ON

# 构建
cmake --build .

# 安装（默认：系统包含目录）
cmake --install .

# 安装到自定义位置
cmake --install . --prefix /path/to/custom/location
```

#### 在您的CMake项目中集成

```cmake
# 查找包
find_package(ThreadPoolLite REQUIRED)

# 链接到您的目标
target_link_libraries(your_target ThreadPoolLite::ThreadPoolLite)
```

### 使用xmake

xmake是一个轻量级构建系统，也支持跨平台开发。

#### 基本命令

```bash
# 构建库
xmake

# 构建示例
xmake build example

# 安装库（默认：/usr/local/include/ThreadPoolLite）
xmake install

# 安装到自定义位置
xmake install -o /path/to/custom/location

# 卸载
xmake uninstall
```

## 许可证

本项目衍生自[https://github.com/progschj/ThreadPool](https://github.com/progschj/ThreadPool)，并根据MIT许可证进行许可。详细信息请参阅项目根目录中的[LICENSE](LICENSE)文件。