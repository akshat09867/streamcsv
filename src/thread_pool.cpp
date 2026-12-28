#include "streamcsv/thread_pool.hpp"

#include<vector>
#include<cstddef>
#include<mutex>
#include<condition_variable>
#include<queue>
#include<thread>
#include<functional>
#include<algorithm>
#include<utility>

namespace streamcsv{
    ThreadPool::ThreadPool(std::size_t num_threads){
        num_threads = std::max<std::size_t>(1, num_threads);
        workers_.reserve(num_threads);
            for(std::size_t i=0;i<num_threads;i++){
                workers_.emplace_back([this](){
                    while(true){
                        std::function<void()> task_;
                    {
                        std::unique_lock<std::mutex> lock(mx_);
                        cv_.wait(lock, [this](){
                            return stop_ || !tasks_.empty();
                        });

                        if(stop_ && tasks_.empty()) return;

                        task_ = std::move(tasks_.front());
                        tasks_.pop();
                    }
                    task_();
                    }
                });
            }
    }
    void ThreadPool::enqueue(std::function<void()> task){
        {
            std::lock_guard<std::mutex> lock(mx_);
            if(stop_) return;
            tasks_.emplace(std::move(task));
        }
        cv_.notify_one();
    }

    ThreadPool::~ThreadPool(){
        {
        std::lock_guard<std::mutex> lock(mx_);
         stop_ =true;
        }

        cv_.notify_all();
        for(std::thread& worker: workers_){
            if(worker.joinable()) worker.join();
        }
    }
}
