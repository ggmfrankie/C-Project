//
// Created by Stefan on 15.12.2026.
//

#pragma once
#include <optional>

namespace ggm {
    template<typename T>
    class Optional {
        [[no_unique_address]] T data;
        bool mIsActive = false;

    public:
        Optional() {}

        Optional(const T& data) : data(data) {}
        Optional(T&& data) : data(std::move(data)) {}
    };
} // ggm
