//
// Created by ertls on 02.03.2026.
//

#pragma once
#include "../EngineDefines.hpp"
#include <functional>

namespace ggm {
    class EngineTask {
        std::function<void()> mFunction;
    public:
        explicit EngineTask(std::function<void()> fn);
        ~EngineTask() = default;
        void execute() const;
    };

}
