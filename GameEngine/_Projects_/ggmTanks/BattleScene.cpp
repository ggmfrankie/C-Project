//
// Created by Stefan on 18.10.2026.
//
#include "BattleScene.hpp"

#include "GuiInterface.h"
#include "Engine/Core/EntityComponentSystem/Core/RenderContext.hpp"
#include "Engine/Core/EntityComponentSystem/Systems/IO/InputHandler.hpp"
#include "Engine/Core/EntityComponentSystem/Systems/Physics/PlayerController.hpp"
#include "Engine/Core/EntityComponentSystem/Systems/Render/MeshRenderer2D.hpp"
#include "Engine/Core/EntityComponentSystem/Systems/Loader/MeshLoader2D.hpp"
#include "Engine/Core/EntityComponentSystem/Systems/Loader/TextureLoader.hpp"
#include "Engine/Core/EntityComponentSystem/Systems/Physics/Physics2D.hpp"
#include "Engine/Core/EntityComponentSystem/Systems/Render/DebugRenderer.hpp"
#include "Engine/Core/Gui/Test/Test.hpp"

namespace ggmTanks {
    using namespace ggm;

    BattleScene::BattleScene() :
        mTerrain(1000, 800)
    {}

    void BattleScene::init() {

        Test::testGui();

        auto testEntity = [this] {
            mComponentRegistry.createEntity(
                MeshDataQuad{},
                TextureLocation{"ERROR.png"},
                Transformation{{100, 100}, {40, 20}}
            );
        };

        for (int i = 0; i < 5; ++i) {
            testEntity();
        }

        mComponentRegistry.createEntity(
            MeshDataQuad{},
            TextureLocation{"Black.png"},
            Transformation{{10, 20}, {80, 70}},
            PlayerControlled{&mCamera},
            PhysicsObjectCircle{.radius = 40, .mass = 1}
        );

        mTerrain.registerMesh(mComponentRegistry);
        mTank.registerEntities(mComponentRegistry);

        MeshLoader2D::load(mComponentRegistry);
        TextureLoader::load(mComponentRegistry);
    }

    void BattleScene::render(int width, int height) {
        mCamera.updateScreenDims(width, height);
        const RenderContext context {mCamera, width, height};

        MeshRenderer2D::draw(mComponentRegistry, context);
        DebugRenderer::draw(mComponentRegistry, context);
        gui_render();
    }

    void BattleScene::update(float deltaTime) {
        InputHandler::update(mComponentRegistry);

        updateCamera(deltaTime);

        gui_update();
        mTerrain.update(mComponentRegistry, mCamera.screenToWorld(InputHandler::getCursorPos()));

        Physics2D::update(mComponentRegistry, deltaTime);
        PlayerController::move(mComponentRegistry, deltaTime);
    }

    void BattleScene::updateCamera(float deltaTime) {

        constexpr float STEP = 200.f;

        const float step = STEP * deltaTime;

        Vector2f pos {};
        if (InputHandler::isKeyDown(Key::LEFT)) pos.x = -step;
        if (InputHandler::isKeyDown(Key::RIGHT)) pos.x = step;

        if (InputHandler::isKeyDown(Key::UP)) pos.y = step;
        if (InputHandler::isKeyDown(Key::DOWN)) pos.y = -step;

        mCamera.moveBy(pos);
    }
}
