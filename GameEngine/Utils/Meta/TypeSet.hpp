//
// Created by Stefan on 16.11.2026.
//

#pragma once
#include <concepts>
#include <ggmdef.hpp>

namespace ggm {
    namespace Details {
        template<typename... Ts>
        struct AllUniqueImpl;

        template<typename T, typename... Ts>
        struct AllUniqueImpl<T, Ts...> {
            static constexpr bool value = (!std::same_as<T, Ts> && ...) && AllUniqueImpl<Ts...>::value;
        };

        template<>
        struct AllUniqueImpl<> {
            static constexpr bool value = true;
        };

        template<std::size_t index, typename Curr, typename... Ts>
        struct GetTypeAtImpl {
            using type = GetTypeAtImpl<index-1, Ts...>::type;
        };

        template<typename Curr, typename... Ts>
        struct GetTypeAtImpl<0, Curr, Ts...> {
            using type = Curr;
        };

        template<std::size_t index, typename... Ts>
        using GetTypeAt = GetTypeAtImpl<index, Ts...>::type;

        template<typename... Ts>
        constexpr bool AllUnique = [] consteval {
            static_assert(AllUniqueImpl<Ts...>::value, "Type occurs more than once in type pack");
            return true;
        }();

        template<typename T, typename... Ts>
        static consteval u64 componentId() {
            constexpr bool matches[] = {
                std::is_same_v<T, Ts>...
            };

            for (u64 i = 0; i < sizeof...(Ts); ++i) {
                if (matches[i]) return i;
            }

            throw "Component not found";
        }

        template<u64 N, typename... Ts>
        static consteval std::array<const char*, N> getAllNames() {
            std::array<const char*, N> out;
            (
                (out[Details::componentId<std::remove_cvref_t<Ts>, Ts...>()] = Types::name<Ts>()), ...
            );
            return out;
        };
    }

    template<typename... Ts>
        requires Details::AllUnique<Ts...>
    struct TypeSet {
        static constexpr std::size_t size = sizeof...(Ts);

        static constexpr bool empty = false;

        template<typename Searched>
        static constexpr bool contains = (std::same_as<std::remove_cvref_t<Searched>, Ts> || ...);

        template<typename Searched>
        static constexpr u64 index = Details::componentId<std::remove_cvref_t<Searched>, Ts...>();

        template<u64 N>
        static constexpr std::array<const char*, N> allNames = Details::getAllNames<sizeof...(Ts), Ts...>();

        template<u64 index>
        using at = Details::GetTypeAt<index, Ts...>;

        template<typename... Inserted>
            requires Details::AllUnique<Inserted...>
        using insert = TypeSet<Ts..., Inserted...>;
    };

    template<>
    struct TypeSet<> {
        static constexpr std::size_t size = 0;

        static constexpr bool empty = true;

        template<typename Searched>
        static constexpr bool contains = false;

        static constexpr std::array<const char*, 0> allNames;

        template<typename Inserted>
        using insert = TypeSet<Inserted>;
    };

    template<typename... Ts>
    using CleanTypeSet = TypeSet<std::remove_cvref_t<Ts>...>;
}
