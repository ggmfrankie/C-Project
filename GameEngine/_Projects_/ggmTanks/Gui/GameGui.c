//
// Created by Stefan on 07.11.2026.
//

#include "GameGui.h"

#include <assert.h>

#include "GuiColors.h"

#include "GUI/GuiElement/GuiElement.h"
#include "GuiCallbacks.hpp"
#include "GUI/GuiElement/ElementTypes/ScrollArea.h"
#include "GUI/GuiElement/ElementTypes/Scrollbar.h"
#include "GUI/GuiElement/ElementTypes/TextField.h"

static ElementHandle ggmTanks_simpleButton(const char* text, const char* name, bool (*onClick)(Element* element), const char* icon) {
    return Element_new((ElementSettings){
        .color = GUI_COLOR_GRAYSCALE(0.190),
        .padding = {5, 5, 5, 5},
        .childGap = 5,
        .cornerRadius = 7,
        .layoutDirection = LAYOUT_RIGHT,
        .canBeHovered = true,
        .onClick = onClick,
        .name = name,
        .transparency = .4
    },
        Element_new((ElementSettings){
            .texture = icon,
            .minWidth = 25,
            .minHeight = 30,
            .color = GUI_COLOR_WHITE,
            .grow = true,
            .notSelectable = true
        }),
        Element_new((ElementSettings){
            .color = GUI_COLOR_GRAYSCALE(0.230),
            .cornerRadius = 5,
            .padding = {5,5,5,7},
            .text = text,
            .textColor = GUI_COLOR_LIGHTGRAY1,
            .transparency = 1,
            .notSelectable = true
        })
    );
}

static ElementHandle ggmTanks_simpleDisplay(const char* text, const char* name) {
    return Element_new((ElementSettings){
        .color = GUI_COLOR_GRAYSCALE(0.190),
        .padding = {5, 5, 5, 5},
        .childGap = 5,
        .cornerRadius = 7,
        .layoutDirection = LAYOUT_RIGHT,
        .transparency = .4
    },
        Element_new((ElementSettings){
            .color = GUI_COLOR_GRAYSCALE(0.230),
            .cornerRadius = 5,
            .padding = {5,5,5,7},
            .text = text,
            .textColor = GUI_COLOR_LIGHTGRAY1,
            .transparency = 1,
            .notSelectable = true,
            .name = name,
        })
    );
}

static ElementHandle ggmTanks_debugStats() {
    return Element_new((ElementSettings){
            .cornerRadius = 10,
            .color = GUI_COLOR_GRAYSCALE(0.130),
            .childGap = 10,
            .padding = {10, 10, 10, 10},
            .draggable = true,
            .posMode = POS_RELATIVE,
            .transparency = 0.10,
            .pos = {400, 0},
            .name = "debug_stats"
        },
            Element_new((ElementSettings){
                .transparency = 1.0,
                .text = "Debug Stats",
                .textColor = GUI_COLOR_LIGHTGRAY1,
                .notSelectable = true
            }),

            ggmTanks_simpleDisplay("Active archetypes: 0", "archetype_counter")

        );
}

static ElementHandle ggmTanks_debugControls() {
    return Element_new((ElementSettings){
            .cornerRadius = 10,
            .color = GUI_COLOR_GRAYSCALE(0.130),
            .childGap = 10,
            .padding = {10, 10, 10, 10},
            .draggable = true,
            .posMode = POS_RELATIVE,
            .transparency = 0.10
        },
            Element_new((ElementSettings){
                .transparency = 1.0,
                .text = "Debug Menu",
                .textColor = GUI_COLOR_LIGHTGRAY1,
                .notSelectable = true
            }),

            ggmTanks_simpleButton("Toggle debug view", nullptr, ggmTanks_onClick_toggleDebugView, "Icons/DebugIcon.png"),
            ggmTanks_simpleButton("Reload Terrain", "terrain_reload", nullptr, "Icons/RefreshIcon.png"),
            ggmTanks_simpleButton("Close Window", nullptr, ggmTanks_onClick_closeWindow, "Icons/WhiteX.png"),

            TextField_new((ElementSettings){
                .color = GUI_COLOR_GRAYSCALE(0.190),
                .grow = true,
                .minHeight = 20,
                .padding = {5, 5, 5, 5},
                .cornerRadius = 7,
                .textColor = GUI_COLOR_LIGHTGRAY1,
            }, nullptr)
        );
}

void ggmTanks_createDebugMenu(ElementHandle root) {
    gui_addTextures(
        "Icons/WhiteX.png",
        "Pointer Schematic.png",
        "Icons/RefreshIcon.png",
        "Icons/DebugIcon.png",
        "Icons/DebugBug.png"
    );

    Element_addChildren(root,
        ggmTanks_debugControls(),
        ggmTanks_debugStats()
    );
}

ArchetypeDisplayHandles ggmTanks_createNewArchetypeDisplay(size_t n, const char* componentNames[]) {
    const ElementHandle* it = Element_getElement("debug_stats");
    assert(it && "Parent 'debug_stats' screen is missing");
    const ElementHandle parent = *it;

    ElementHandle entityCounterHandle;
    ScrollArea scrollArea;

    // TODO: fix ScrollArea

    const ElementHandle archetypeHandle = Element_new((ElementSettings){
            .cornerRadius = 10,
            .color = GUI_COLOR_GRAYSCALE(0.130),
            .childGap = 10,
            .padding = {10, 10, 10, 10},
            .transparency = 0.10,
            .pos = {400, 0}
        },
            Element_new((ElementSettings){
                .transparency = 1.0,
                .text = "Archetype",
                .textColor = GUI_COLOR_LIGHTGRAY1,
                .notSelectable = true
            }),

            entityCounterHandle = ggmTanks_simpleDisplay("Active elements: 0", nullptr),
            (scrollArea = ScrollArea_new((ScrollAreaSettings){
                .backgroundColor = GUI_COLOR_GRAYSCALE(0.230),
                .height = 400,
                .railColor = GUI_COLOR_GRAYSCALE(0.130),
                .sliderColor = GUI_COLOR_WHITE,
                .padding = {10,10,10,10},
                .childGap = 5,
            })).frame
        );

    Element_addChildren(parent,
        archetypeHandle
    );

    for (size_t i = 0; i < n; ++i) {
        Element_addChildren(archetypeHandle,
            ggmTanks_simpleDisplay(componentNames[i], nullptr)
        );
    }

    return (ArchetypeDisplayHandles){
        .parent = archetypeHandle,
        .entityCount = entityCounterHandle
    };
}
