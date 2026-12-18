//
// Created by Stefan on 18.12.2026.
//

#pragma once
#include <condition_variable>
#include <functional>
#include <mutex>
#include <queue>
#include <thread>

#include "DataStorage/ArrayList.hpp"

namespace ggm {
    class ThreadPool {
        using Job = std::function<void()>;

        std::mutex mMutex;
        std::condition_variable_any mCondition;

        std::queue<Job> mJobs;
        ArrayList<std::jthread> mWorkers;

    public:
        explicit ThreadPool(u64 threadCount = std::thread::hardware_concurrency());
        void submit(Job job);
    };
} // ggm
