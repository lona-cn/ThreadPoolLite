#include "ThreadPool.hpp"
#include <iostream>
#include <vector>
#include <chrono>
#include <string>

// 一个简单的任务函数，计算斐波那契数列
int fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n-1) + fibonacci(n-2);
}

// 一个带有延迟的任务函数，用于演示异步执行
std::string delayed_greeting(const std::string& name, int delay_ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
    return "Hello, " + name + "! This message was delayed by " + std::to_string(delay_ms) + "ms.";
}

int main() {
    // 创建一个线程池，使用CPU核心数的线程
    ThreadPool pool(std::jthread::hardware_concurrency());
    std::cout << "创建了线程池，线程数: " << std::jthread::hardware_concurrency() << std::endl;
    
    // 示例1: 执行多个计算密集型任务
    std::cout << "\n示例1: 计算斐波那契数列..." << std::endl;
    std::vector<std::future<int>> fib_results;
    
    for (int i = 30; i < 35; ++i) {
        auto result = pool.enqueue(fibonacci, i);
        if (result) {
            fib_results.push_back(std::move(*result));
            std::cout << "提交计算 fibonacci(" << i << ")" << std::endl;
        } else {
            std::cerr << "提交任务失败: " << result.error() << std::endl;
        }
    }
    
    // 获取计算结果
    for (size_t i = 0; i < fib_results.size(); ++i) {
        int n = 30 + i;
        std::cout << "fibonacci(" << n << ") = " << fib_results[i].get() << std::endl;
    }
    
    // 示例2: 执行带延迟的任务
    std::cout << "\n示例2: 执行带延迟的任务..." << std::endl;
    auto greet1 = pool.enqueue(delayed_greeting, "ThreadPool", 1000);
    auto greet2 = pool.enqueue(delayed_greeting, "C++23", 500);
    auto greet3 = pool.enqueue(delayed_greeting, "User", 1500);
    
    if (greet1) std::cout << greet1->get() << std::endl;
    if (greet2) std::cout << greet2->get() << std::endl;
    if (greet3) std::cout << greet3->get() << std::endl;
    
    // 示例3: 使用lambda表达式
    std::cout << "\n示例3: 使用lambda表达式..." << std::endl;
    auto lambda_result = pool.enqueue([](int a, int b) {
        return a * b;
    }, 42, 2);
    
    if (lambda_result) {
        std::cout << "42 * 2 = " << lambda_result->get() << std::endl;
    }
    
    // 测试shutdown功能
    std::cout << "\n测试shutdown功能..." << std::endl;
    pool.shutdown();
    
    // 尝试在shutdown后提交任务（应该会失败）
    auto after_shutdown = pool.enqueue([]() { return 1; });
    if (!after_shutdown) {
        std::cout << "预期的错误: " << after_shutdown.error() << std::endl;
    }
    
    std::cout << "\n示例程序执行完成!" << std::endl;
    return 0;
}