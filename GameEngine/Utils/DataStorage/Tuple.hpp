//
// Created by ggmfrankie on 12/22/26.
//

#pragma once
#include "ggmdef.hpp"

namespace ggm {

    template<typename... Ts>
    class Tuple {
        template<u64 N, typename T, typename... Rest>
        struct NthElement {
            using Next = NthElement<N+1, Rest...>;

            static constexpr u64 index = N;
            T value;
            Next next;

            explicit NthElement(T value, Rest... values) :
                value(value),
                next(values...)
            {}
        };

        template<u64 N>
        struct NthElement<N, void, void> {
            static constexpr u64 index = N;

            explicit NthElement(auto)
            {}
        };

        NthElement<0, Ts...> mFirst;

        template<typename T>
        explicit Tuple(T&& firstVal, Ts&&... restValues) :
            mFirst(firstVal, restValues...)
        {}

    public:
        explicit Tuple(Ts... values) :
            Tuple(values...)
        {}

        auto frist() {
            return mFirst.value;
        }
    };
} // ggm

