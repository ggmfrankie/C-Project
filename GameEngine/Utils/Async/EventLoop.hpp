//
// Created by Stefan on 18.12.2026.
//

#pragma once
#include <coroutine>

namespace ggm::EventLoop {
    enum class Execution {
        MAIN,
        WORKER
    };

    void submit(std::coroutine_handle<> handle, Execution execution = Execution::MAIN);

    void update();
} // ggm
