//
// Created by Stefan on 18.12.2026.
//

#include "ThreadPool.hpp"

namespace ggm {
    ThreadPool::ThreadPool(u64 threadCount) :
        mWorkers(threadCount)
    {
        for (u64 i = 0; i < threadCount; ++i) {
            mWorkers.insert([this](std::stop_token stop) {
               while (not stop.stop_requested()) {
                   Job job;
                   {
                       std::unique_lock lock(mMutex);
                       mCondition.wait(lock, stop, [this] {
                           return not mJobs.empty();
                       });

                       if (stop.stop_requested()) return;

                       job = std::move(mJobs.front());
                       mJobs.pop();
                   }
                   job();
               }
            });
        }
    }

    void ThreadPool::submit(Job job) {
        {
            std::lock_guard lock(mMutex);
            mJobs.push(std::move(job));
        }
        mCondition.notify_one();
    }
} // ggm