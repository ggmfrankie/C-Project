//
// Created by Stefan on 17.12.2026.
//

#pragma once
#include <algorithm>

#include "ggmdef.hpp"
#include "StringView.hpp"

namespace ggm {
    template<u64 N>
    struct ConstStr {
        char value[N]{};

        constexpr ConstStr(const char (&str)[N]) {
            std::copy_n(str, N, value);
        }

        explicit constexpr ConstStr(const char* str, u64 len) {
            if not consteval { Assert::check(N > len, {"ConstStr size is to small"}); }
            std::copy_n(str, len, value);
            value[len] = '\0';
        }

        constexpr operator StringView() const {
            return StringView{value, N-1};
        }

        constexpr const char* data() const {
            return value;
        }

        friend std::ostream& operator<<(std::ostream& os, const ConstStr& str) {
            return os.write(str.value, N-1);
        }
    };
} // ggm
