//
// Created by Stefan on 20.10.2026.
//

#include "PlayerController.hpp"

#include "Engine/Core/EntityComponentSystem/Systems/IO/InputHandler.hpp"
#include "GLFW/glfw3.h"

namespace ggm::PlayerController {
    void moveEntities(float deltaTime, std::span<PhysicsObjectCircle> physicsObjects, std::span<PlayerControlled> playerControllers) {
        for (auto[object, controller] : std::views::zip(physicsObjects, playerControllers)) {
            constexpr float STEP = 50000.f;

            const float step = STEP * deltaTime;

            if (InputHandler::isKeyDown(Key::A)) {
                object.acceleration.x = -step;
            }
            if (InputHandler::isKeyDown(Key::D)) {
                object.acceleration.x = step;
            }

            if (InputHandler::isKeyDown(Key::W)) {
                object.acceleration.y = step;
            }
            if (InputHandler::isKeyDown(Key::S)) {
                object.acceleration.y = -step;
            }

            if (controller.camera) controller.camera->moveTo(object.position);
        }
    }
}

