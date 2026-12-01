//
// Created by Stefan on 20.10.2026.
//

#pragma once
#include "Engine/Core/EntityComponentSystem/ComponentRegistry.hpp"
#include "Engine/Core/EntityComponentSystem/Components/PlayerControlled.hpp"
#include "Engine/Core/EntityComponentSystem/Components/Physics/PhysicsObjectCircle.hpp"

namespace ggm::PlayerController {

    void moveEntities(float deltaTime, std::span<PhysicsObjectCircle> physicsObjects, std::span<PlayerControlled> playerControllers);

    template<typename... Components>
        requires ContainsType<PhysicsObjectCircle, Components...> && ContainsType<PlayerControlled, Components...>
    void move(ComponentRegistry<Components...>& registry, float deltaTime) {
        for (auto&[count, entities, physicsObjects, playerControllers] : registry.getEntities(All<PhysicsObjectCircle, PlayerControlled>{})) {
            moveEntities(deltaTime, physicsObjects, playerControllers);
        }
    }
}
