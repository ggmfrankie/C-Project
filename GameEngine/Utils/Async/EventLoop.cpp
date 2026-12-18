//
// Created by Stefan on 18.12.2026.
//

#include "EventLoop.hpp"

#include <queue>

#include "ggmdef.hpp"
#include "ThreadPool.hpp"

namespace ggm::EventLoop {
    static std::queue<std::coroutine_handle<>> gQueue;
    static ThreadPool gThreadPool;
    std::mutex gQueueMutex;

    void submit(std::coroutine_handle<> handle, Execution execution) {
        if (not handle) return;

        switch (execution) {
            case Execution::MAIN: {
                std::lock_guard lock(gQueueMutex);
                gQueue.push(handle);
            } break;
            case Execution::WORKER: {
                gThreadPool.submit([handle] {
                    if (handle and not handle.done()) {
                        handle.resume();
                    }
                });
            } break;
        }
    }

    void update() {
        u64 count;
        {
            std::lock_guard lock(gQueueMutex);
            count = gQueue.size();
        }

        while (count--) {
            std::coroutine_handle<> handle;
            {
                std::lock_guard lock(gQueueMutex);

                handle = gQueue.front();
                gQueue.pop();
            }

            if (handle and not handle.done()) {
                handle.resume();
            }
        }
    }
} // ggm