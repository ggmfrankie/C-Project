//
// Created by Stefan on 03.12.2026.
//

#pragma once
#include "_Projects_/ggmTanks/Registry.hpp"

namespace ggmTanks {
    class Tank {
        ggm::Entity mBody;
        ggm::Entity mTurret;

    public:
        explicit Tank();

        void registerEntities(Registry& registry);
    };
} // ggm
