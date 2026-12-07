//
// Created by Stefan on 03.12.2026.
//

#include "Tank.hpp"

namespace ggmTanks {
    using namespace ggm;

    Tank::Tank()
    {}

    void Tank::registerEntities(Registry& registry) {
        mBody = registry.createEntity(MeshDataQuad{}, Transformation{.dimensions = {200, 20}, .position = {200, 200}}, TextureLocation{"Tanks/TurretBarrel.png"}, Color::RED);


    }
} // ggm