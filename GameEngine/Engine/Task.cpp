//
// Created by ertls on 02.03.2026.
//
//module ggm.Task;
#include "EngineTask.hpp"

namespace ggm {
    void EngineTask::execute() const {
        mFunction();
    }
    EngineTask::EngineTask(std::function<void()> fn): mFunction(std::move(fn)){}
} // ggm