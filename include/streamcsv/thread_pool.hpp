#pragma once

#include<cstddef>
#include<vector>
#include<thread>
#include<mutex>
#include<condition_variable>
#include<queue>
#include<functional>

namespace streamcsv{
    class ThreadPool{
        std::vector<std::thread> workers_;
        std::mutex mx_;
        std::condition_variable cv_;
        bool stop_ = false;
        std::queue<std::function<void()>> tasks_;
        public:
            explicit ThreadPool(std::size_t num_threads);
            ~ThreadPool();
            void enqueue(std::function<void()> task);
            ThreadPool(const ThreadPool&) = delete;
            ThreadPool& operator= (const ThreadPool&)= delete;
            ThreadPool(ThreadPool&&) = delete;
            ThreadPool& operator = (ThreadPool&&) = delete;
    };
}
