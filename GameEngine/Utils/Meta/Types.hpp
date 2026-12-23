//
// Created by Stefan on 04.12.2026.
//

#pragma once
#include "DataStorage/String/ConstString.hpp"
#include "DataStorage/String/StringView.hpp"

namespace ggm::Types {
    namespace Details {
        template<typename T>
        static consteval StringView getExpression() {
            return __PRETTY_FUNCTION__;
        }
    }

    template<typename T>
    constexpr ConstStr name = [] consteval {
        constexpr StringView expression = Details::getExpression<T>();
        constexpr u64 index = expression.findAfter("T = ");

        static_assert(expression.size() > 0);

        constexpr auto finalName = expression.substr(index, expression.size() - index);
        return ConstStr<finalName.size() + 1> {finalName.begin(), finalName.size()-1};
    }();
}
