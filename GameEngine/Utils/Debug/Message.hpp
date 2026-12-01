//
// Created by Stefan on 11.11.2026.
//

#pragma once
#include <format>

#include "../DataStorage/String/String.hpp"

namespace ggm {
    struct Message {
        template<typename... Args>
        // ReSharper disable once CppNonExplicitConvertingConstructor
        constexpr Message(std::format_string<Args...> fmt, Args&&... args) :
            data(std::format(fmt, std::forward<Args>(args)...))
        {}

        constexpr Message() = default;

        String data;
    };
}
