//
// Created by Stefan on 11.10.2026.
//

#include "TankGame.hpp"

#include "GuiInterface.h"
#include "Gui/GameGui.h"
#include "Render/Screen.hpp"

namespace ggmTanks {
    TankGame::TankGame() {

    }

    TankGame::~TankGame() {

    }

    void TankGame::preInit(ggm::EngineContext&& e) {
        mContext = e;
    }

    void TankGame::postInit() {
        gui_init(mContext.screen->getWindowHandle(), mContext.screen->getWidth(), mContext.screen->getHeight(), ggmTanks_createDebugMenu);
        mContext.screen->attachScene(&mScene);
        //glfwSetInputMode(mContext.screen->getWindowHandle(), GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }

    void TankGame::onUpdate(double deltaTime) {

    }

    void TankGame::onShutdown() {

    }
} // ggmTanks