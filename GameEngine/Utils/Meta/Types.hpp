//
// Created by Stefan on 04.12.2026.
//

#pragma once
#include "DataStorage/String/StringView.hpp"

namespace ggm::Types {
    namespace Details {
        template<typename T>
        static consteval StringView getExpression() {
            return __PRETTY_FUNCTION__;
        }
    }

    template<typename T>
    constexpr StringView name = [] consteval {
        constexpr StringView expression = Details::getExpression<T>();
        constexpr u64 index = expression.findAfter("T = ");

        static_assert(expression.size() > 0);
        static_assert(expression.find("T") != StringView::npos);
        static_assert(expression.find("T =") != StringView::npos);
        static_assert(expression.find("T = ") != StringView::npos);

        return expression.substr(index, expression.size() - index);
    }();
}
