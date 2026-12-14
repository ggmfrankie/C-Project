//
// Created by Stefan on 28.11.2026.
//

#pragma once
#include <memory>
#include <cstring>

#include "ggmdef.hpp"

namespace ggm::Memory {
    template<typename InputIterator, typename DestinationIterator>
    constexpr void uninitializedCopy(InputIterator first, InputIterator last, DestinationIterator destination) noexcept {
        for (; first != last; ++first, ++destination) {
            std::construct_at(std::addressof(*destination), *first);
        }
    }

    template<typename T>
    constexpr bool equals(T* a, T* b, u64 len) {
        if consteval {
            for (u64 i = 0; i < len; ++i) {
                if (a[i] != b[i]) return false;
            }
            return true;
        } else {
            return memcmp(a, b, len * sizeof(T)) == 0;
        }
    }
}
