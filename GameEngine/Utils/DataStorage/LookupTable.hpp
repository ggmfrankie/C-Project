//
// Created by ggmfrankie on 12/2/26.
//

#pragma once
#include <functional>

#include "ggmdef.hpp"

namespace ggm {
    template<typename Key, typename Value, typename Hash = std::hash<Key>>
    class LookupTable {
        struct Object {
            Key key;
            Value value;
        };

        u64 mSeed = 2777489234887324883;
    };
}


