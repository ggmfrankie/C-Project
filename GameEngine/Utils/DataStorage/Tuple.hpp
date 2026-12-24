//
// Created by ggmfrankie on 12/22/26.
//

#pragma once
#include "ggmdef.hpp"

namespace ggm {
    template<typename... Ts>
    class Tuple;

    template<>
    class Tuple<> {};

    template<typename... Ts>
    class Tuple {
        template<u64 N, typename... Rest>
        struct NthElement;

        template<u64 N, typename T, typename... Rest>
        struct NthElement<N, T, Rest...> {
            using Next = NthElement<N+1, Rest...>;

            static constexpr u64 index = N;
            T value;
            Next next;

            constexpr explicit NthElement(T value, Rest... values) :
                value(std::move(value)),
                next(std::move(values)...)
            {}
        };

        template<u64 N>
        struct NthElement<N> {
            static constexpr u64 index = N;
        };

        template<u64 index, typename Element, typename Self>
        constexpr auto& getRec(this Self&& self, Element& curr) {
            if constexpr (Element::index == index) return curr;
            else if constexpr (requires {curr.next;}) {
                return self.template getRec<index>(curr.next);
            } else {
                static_assert(true, "Out of Bounds");
            }
        }

        template<std::size_t index, typename Curr, typename... Rest>
        struct GetTypeAtImpl {
            using type = GetTypeAtImpl<index-1, Rest...>::type;
        };

        template<typename Curr, typename... Rest>
        struct GetTypeAtImpl<0, Curr, Rest...> {
            using type = Curr;
        };

        NthElement<0, Ts...> mFirst;

    public:
        constexpr explicit Tuple(Ts... values) :
            mFirst(std::move(values)...)
        {}

        consteval u64 size() const {
            return sizeof...(Ts);
        }

        template<u64 index, typename Self>
        constexpr auto& get(this Self&& self) {
            static_assert(index < sizeof...(Ts));
            return self.template getRec<index>(self.mFirst).value;
        }

        template<u64 index>
        using type = std::remove_cvref_t<typename GetTypeAtImpl<index, Ts...>::type>;
    };
} // ggm