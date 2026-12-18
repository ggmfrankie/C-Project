//
// Created by ertls on 02.03.2026.
//
#include "GuiTasks.hpp"

#include "GameEngine.hpp"
#include "GuiInterface.h"
#include "../Scene/3D/Scene3D.hpp"
#include "_Projects_/TFE/TFE.h"
#include "../../../GUIEngine/GUI/GuiElement/IO/Update.h"


extern "C" void update_setFovHighlight(void* data) {
    ElementHandle* seventy = gui_get("btn_fov_70");
    ElementHandle* ninety = gui_get("btn_fov_90");
    if (!seventy) return;
    if (const float fov = *static_cast<float *>(data); fov == 70.0f) {
        gui_setColor(*seventy, 0.3, 0.2, 0.2);
        gui_resetColor(*ninety);
    } else {
        gui_resetColor(*seventy);
        gui_setColor(*ninety, 0.3, 0.2, 0.2);
    }
    delete static_cast<float *>(data);
}

extern "C" void Engine_runCommand(void* commandString) {
    std::string s = {static_cast<char *>(commandString)};
    ggm::GameEngine::Get().pushTask(
        ggm::EngineTask( [s] {
                ggm::GameEngine::Get().getCommandRegistry().run(s);
            }
        )
    );
    free(commandString);
}

extern "C" void Engine_changeFOV(void* FOV) {
    float fovValue = *static_cast<float*>(FOV);
    ggm::GameEngine::Get().pushTask(
        ggm::EngineTask( [fovValue] {
                dynamic_cast<ggm::Scene3D&>(ggm::GameEngine::Get().getScreen().getScene()).getCamera().setFOV(fovValue);
                auto* payload = new float(fovValue);
                gui_pushUpdate(update_setFovHighlight, payload);
            }
        )
    );
}

extern "C" void update_chessGame(void*) {
    gui_setActive(*gui_get("start screen"), true);
}

extern "C" void TFE_gameCreate(void*) {
    TFE_newGame();
    gui_setActive(*gui_get("TFE_board"), true);
}
