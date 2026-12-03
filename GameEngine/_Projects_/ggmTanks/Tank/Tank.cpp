//
// Created by Stefan on 03.12.2026.
//

#include "Tank.hpp"

namespace ggmTanks {
    Tank::Tank(Registry& registry) :
        mRegistry(registry)
    {
        mRegistry.createEntity();
    }
} // ggm