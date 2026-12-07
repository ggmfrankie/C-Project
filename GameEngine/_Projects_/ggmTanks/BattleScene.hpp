//
// Created by Stefan on 18.10.2026.
//

#pragma once
#include "Registry.hpp"
#include "Engine/Core/EntityComponentSystem/ComponentRegistry.hpp"
#include "Engine/Core/EntityComponentSystem/Core/Camera2D.hpp"
#include "Games/Scene/IScene.hpp"
#include "Tank/Tank.hpp"
#include "Terrain/Terrain.hpp"

namespace ggmTanks {
    class BattleScene : public ggm::IScene {
        Registry mComponentRegistry {};

        Tank mTank {};
        Terrain mTerrain;

        ggm::Camera2D mCamera {};

        void updateCamera(float deltaTime);

    public:
        explicit BattleScene();

        void init() override;

        void render(int width, int height) override;
        void update(float deltaTime) override;
    };
} // ggm
