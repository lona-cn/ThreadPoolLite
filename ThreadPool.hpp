#pragma once
#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <future>
#include <functional>
#include <stop_token>
#include <utility>
#include <expected>
#include <iostream>

// C++23 ThreadPool
class ThreadPool {
public:
    explicit ThreadPool(std::size_t thread_count = std::jthread::hardware_concurrency());
    ~ThreadPool();

    // 支持任意可调用对象，完美转发
    template <typename F, typename... Args>
    auto enqueue(F&& f, Args&&... args)
        -> std::expected<std::future<std::invoke_result_t<F, Args...>>, std::string>;

    void shutdown();

private:
    void worker_loop(std::stop_token stoken);

    std::vector<std::jthread> workers_;                     // 自动 join
    std::queue<std::move_only_function<void()>> tasks_;     // C++23 move-only function
    std::mutex queue_mutex_;
    std::condition_variable_any condition_;                 // 支持 stop_token
    bool stopping_ = false;
};

//-----------------------------------------
// Implementation
//-----------------------------------------

inline ThreadPool::ThreadPool(std::size_t thread_count)
{
    workers_.reserve(thread_count);
    for (std::size_t i = 0; i < thread_count; ++i) {
        workers_.emplace_back([this](std::stop_token stoken) {
            this->worker_loop(stoken);
        });
    }
}

inline void ThreadPool::worker_loop(std::stop_token stoken)
{
    for (;;) {
        std::move_only_function<void()> task;

        {
            std::unique_lock lock(queue_mutex_);

            condition_.wait(lock, stoken, [this] {
                return stopping_ || !tasks_.empty();
            });

            if (stoken.stop_requested() || (stopping_ && tasks_.empty()))
                return;

            task = std::move(tasks_.front());
            tasks_.pop();
        }

        task();
    }
}

template <typename F, typename... Args>
auto ThreadPool::enqueue(F&& f, Args&&... args)
    -> std::expected<std::future<std::invoke_result_t<F, Args...>>, std::string>
{
    using return_type = std::invoke_result_t<F, Args...>;

    auto task = std::make_shared<std::packaged_task<return_type()>>(
        [fn = std::forward<F>(f), ...captured_args = std::forward<Args>(args)]() mutable {
            return std::invoke(std::move(fn), std::move(captured_args)...);
        });

    std::future<return_type> res = task->get_future();

    {
        std::scoped_lock lock(queue_mutex_);
        if (stopping_)
            return std::unexpected("enqueue on stopped ThreadPool");

        tasks_.emplace([task]() { (*task)(); });
    }
    condition_.notify_one();
    return res;
}

inline void ThreadPool::shutdown()
{
    {
        std::scoped_lock lock(queue_mutex_);
        stopping_ = true;
    }
    condition_.notify_all();
}

inline ThreadPool::~ThreadPool()
{
    shutdown();
    // std::jthread 自动 join，无需手动管理
}