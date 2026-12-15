//
// Created by Stefan on 04.12.2026.
//

#pragma once
#include "DataStorage/String/StringView.hpp"

namespace ggm::Types {
    namespace Details {
        template<typename T>
        static constexpr StringView getExpression() {
            return __PRETTY_FUNCTION__;
        }
    }

    template<typename T>
    constexpr StringView name() {
        constexpr StringView expression = Details::getExpression<T>();
        constexpr u64 index = expression.findAfter("T = ");

        return expression.substr(index);
    }
}
