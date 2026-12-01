//
// Created by Stefan on 01.12.2026.
//

#pragma once
#include "ggmdef.hpp"

namespace ggm {
    class SStringView {
        using Iterator = const char*;

        static constexpr u64 POINTER_MASK = 0x00'ff'ff'ff'ff'ff'ff'ff;
        static constexpr u64 LENGTH_MASK  = ~POINTER_MASK;

        u64 mData {};

    public:
        constexpr auto data() const -> const char* {
            return reinterpret_cast<const char*>(mData & POINTER_MASK);
        }

    };
} // ggm
