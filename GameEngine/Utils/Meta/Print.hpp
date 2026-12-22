//
// Created by ggmfrankie on 12/22/26.
//
#pragma once
#include <type_traits>

#include "DataStorage/String/ConstString.hpp"

namespace ggm::Print {
    namespace Details {
        template <auto... val>
        struct Print;
    }

    template<bool condition, ConstStr text, auto... data>
    consteval void Assert() {
        std::conditional_t<condition, int, Details::Print<text, data...>> _ {};
    }

} // ggm

