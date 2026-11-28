//
// Created by Stefan on 28.11.2026.
//

#pragma once
#include <memory>

namespace ggm::Memory {
    template<typename InputIterator, typename DestinationIterator>
    constexpr void uninitializedCopy(InputIterator first, InputIterator last, DestinationIterator destination) noexcept {
        for (; first != last; ++first, ++destination) {
            std::construct_at(std::addressof(*destination), *first);
        }
    }
}
