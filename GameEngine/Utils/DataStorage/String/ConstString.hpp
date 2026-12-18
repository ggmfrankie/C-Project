//
// Created by Stefan on 17.12.2026.
//

#pragma once
#include <algorithm>

#include "ggmdef.hpp"

namespace ggm {
    template<u64 N>
        struct ConstStr {
        char value[N]{};

        constexpr ConstStr(const char (&str)[N]) {
            std::copy_n(str, N, value);
        }
    };
} // ggm
