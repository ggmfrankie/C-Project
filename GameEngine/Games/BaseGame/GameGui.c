//
// Created by Stefan on 27.02.2026.
//

#include "GameGui.h"

#include <stdio.h>
#include <stdlib.h>

#include "GuiColors.h"
#include "GuiInterface.h"
#include "GUI/GuiElement/CallbackHelper.h"
#include "GuiTasks.hpp"
#include "_Projects_/Chess/ChessGame.h"
#include "_Projects_/TFE/TFE.h"
#include "GUI/GuiElement/GuiElement.h"
#include "GUI/GuiElement/ElementTypes/ScrollArea.h"
#include "GUI/GuiElement/ElementTypes/Scrollbar.h"
#include "GUI/GuiElement/ElementTypes/TextField.h"


static void quitTask(void*) {
    puts("Bye World");
    exit(0);
}

static void generateDebugGui(ElementHandle guiRoot) {
    Element_addChildren(guiRoot,
            Element_new((ElementSettings){
                .minHeight = 20,
                .maxHeight = true,
                .notSelectable = true,
                .invisible = true,
                .color = {},
                .posMode = POS_RELATIVE
            },
                Element_new((ElementSettings){
                    .minWidth = 20,
                    .text = "fps",
                    .notSelectable = true,
                    .invisible = true,
                    .name = "fps display"
                })
            )
    );
}

static void generateMainMenuGui(ElementHandle guiRoot) {
    static float fov = 70.0f;
    static float fov2 = 90.0f;
    const Task changeFov70 = {Engine_changeFOV, &fov};
    const Task changeFov90 = {Engine_changeFOV, &fov2};

    const Task runCommand = {Engine_runCommand};

    Element_addChildren(guiRoot,
        Element_new((ElementSettings){
            .name = "Home Screen",
            .pos = {0, 0},
            .padding = (Padding){10, 10, 10, 10},
            .color = {0.78f, 0.78f, 0.78f},
            .draggable = true,
            .childGap = 10,
            .posMode = POS_RELATIVE,
            .transparency = 0.5,
            .cornerRadius = 20.f,
            .minWidth = 0,
            .minHeight = 0
        },
            Element_new((ElementSettings){
                .invisible = true,
                .notSelectable = true,
                .text = "Home Screen",
            }),
            TextField_new((ElementSettings){
                .padding = {10,10,10,10},
                .minWidth = 100,
                .color = {0.88f, 0.88f, 0.91f},
                .cornerRadius = 10,
                .task = runCommand
            }, TextField_runTask),
            Element_new((ElementSettings){
                .padding = {10,10,10,10},
                .minHeight = 20,
                .minWidth = 100,
                .color = {0.88f, 0.88f, 0.91f},
                .onClick = runTaskFun,
                .canBeHovered = true,
                .task = changeFov70,
                .text = "change fov to 70",
                .name = "btn_fov_70",
                .cornerRadius = 10
            }),
            Element_new((ElementSettings){
                .padding = {10,10,10,10},
                .minHeight = 20,
                .minWidth = 100,
                .color = {0.88f, 0.88f, 0.91f},
                .onClick = runTaskFun,
                .canBeHovered = true,
                .task = changeFov90,
                .text = "change fov to 90",
                .name = "btn_fov_90",
                .cornerRadius = 10
            }),
            Element_new((ElementSettings){
                .text = "Start Chess",
                .padding = {10,10,10,10},
                .color = {0.88f, 0.88f, 0.91f},
                .canBeHovered = true,
                .onClick = runTaskFun,
                .task = {update_chessGame},
                .cornerRadius = 10
            }),
            Element_new((ElementSettings){
                .text = "Start 2048",
                .padding = {10,10,10,10},
                .color = {0.88f, 0.88f, 0.91f},
                .canBeHovered = true,
                .onClick = runTaskFun,
                .task = {TFE_gameCreate},
                .cornerRadius = 10
            }),
            Element_new((ElementSettings){
                .text = "Quit",
                .padding = {10,10,10,10},
                .color = {0.88f, 0.88f, 0.91f},
                .canBeHovered = true,
                .onClick = runTaskFun,
                .task = quitTask,
                .cornerRadius = 10
            })
        )
    );
    //gui_setActive("Home Screen", false);
}

static void updatePosDisplay(float normPos, float absPos) {
    char buf[64];
    snprintf(buf, sizeof(buf), "Normalized: %f, Absolute: %f", normPos, absPos);
    gui_setText(*gui_get("posDisplay"), buf);
}

static ElementHandle TestElement() {
    return Element_new((ElementSettings){
        .minWidth = 50,
        .minHeight = 10,
        .color = GUI_COLOR_DARKGRAY3,
        .text = "ja dies ist text",
        .textColor = GUI_COLOR_LIGHTGRAY3,
        .padding = {10,10,10,10},
        .cornerRadius = 5,
    });
}

static void generateTestGui(ElementHandle guiRoot) {
    Element_addChildren(guiRoot,
        Element_new((ElementSettings){
            .color = GUI_COLOR_DARKGRAY2,
            .pos = {400, 400},
            .posMode = POS_RELATIVE,
            .draggable = true,
            .layoutDirection = LAYOUT_RIGHT,
            .padding = {10,10,10, 10},
            .cornerRadius = 10
        },
            ScrollArea_new((ScrollAreaSettings){
                .pos = {},
                .height = 180,
                .backgroundColor = GUI_COLOR_DARKGRAY2,
                .sliderColor = GUI_COLOR_BLACK,
                .railColor = GUI_COLOR_DARKGRAY1,
                .childGap = 5,
                .padding = {5}
            },
                TestElement(),
                TestElement(),
                TestElement(),
                TestElement(),
                TestElement(),
                TestElement(),
                TestElement(),
                TestElement(),
                TestElement(),
                TestElement(),
                TestElement(),
                TestElement(),
                TextField_new((ElementSettings){
                    .padding = {10,10,10,10},
                    .minHeight = 20,
                    .minWidth = 100,
                    .color = {0.88f, 0.88f, 0.91f},
                    .cornerRadius = 10
                }, TextField_runTask)
            )
        )
    );
}

void generateGUI(ElementHandle guiRoot) {
    generateDebugGui(guiRoot);
    generateMainMenuGui(guiRoot);
    createChessGUI(guiRoot);
    generateTestGui(guiRoot);
    TFE_createGUI(guiRoot);
}
