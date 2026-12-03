//
// Created by Stefan on 03.12.2026.
//

#pragma once
#include "_Projects_/ggmTanks/Registry.hpp"

namespace ggmTanks {
    class Tank {
        Registry& mRegistry;

    public:
        explicit Tank(Registry& registry);
    };
} // ggm
