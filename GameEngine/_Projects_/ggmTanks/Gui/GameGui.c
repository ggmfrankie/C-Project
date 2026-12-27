//
// Created by Stefan on 07.11.2026.
//

#include "GameGui.h"

#include "GuiColors.h"

#include "GUI/GuiElement/GuiElement.h"
#include "GuiCallbacks.hpp"
#include "GUI/GuiElement/ElementTypes/ScrollArea.h"
#include "GUI/GuiElement/ElementTypes/Scrollbar.h"
#include "GUI/GuiElement/ElementTypes/TextField.h"

static ScrollArea archetypesScrollArea;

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

typedef struct {
    ElementHandle root;
    ElementHandle text;
} SimpleDisplay;

static SimpleDisplay ggmTanks_simpleDisplay(const char* text, const char* name, Vec3f color) {
    return ({ SimpleDisplay out; out.root = Element_new((ElementSettings){
        .color = GUI_COLOR_GRAYSCALE(0.190),
        .padding = {5, 5, 5, 5},
        .childGap = 5,
        .cornerRadius = 7,
        .layoutDirection = LAYOUT_RIGHT,
        .transparency = .4
    },
        out.text = Element_new((ElementSettings){
            .color = GUI_COLOR_GRAYSCALE(0.230),
            .cornerRadius = 5,
            .text = text,
            .textColor = color,
            .transparency = 1,
            .notSelectable = true,
            .name = name,
            .textScale = .8f
        })
    ); out;});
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
            .name = "debug_main",
        },
            Element_new((ElementSettings){
                .transparency = 1.0,
                .text = "Debug Stats",
                .textColor = GUI_COLOR_LIGHTGRAY1,
                .notSelectable = true
            }),

            ggmTanks_simpleDisplay("Active archetypes: 0", "archetype_counter", GUI_COLOR_LIGHTGRAY1).root,

            (archetypesScrollArea = ScrollArea_new((ScrollAreaSettings){
                .backgroundColor = GUI_COLOR_GRAYSCALE(0.230),
                .width = 200,
                .height = 300,
                .padding = {0,5,5,5},
                .childGap = 5,
                .sliderColor = GUI_COLOR_LIGHTGRAY1,
                .railColor = GUI_COLOR_GRAYSCALE(0.190),
                .name = "debug_stats",
            })).root
        );
}

static ElementHandle ggmTanks_debugControls() {
    return Element_new((ElementSettings){
            .cornerRadius = 10,
            .color = GUI_COLOR_GRAYSCALE(0.130),
            .childGap = 5,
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
            ggmTanks_simpleButton("Toggle Archetype Info", nullptr, ggmTanks_onClick_toggleArchetypeInfo, "Icons/ToggleIcon.png"),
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
    SimpleDisplay entityCounterDisplay;
    SimpleDisplay byteCounterDisplay;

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

            (entityCounterDisplay = ggmTanks_simpleDisplay("Active elements: 0", nullptr, (Vec3f){.12,.45,.12})).root,
            (byteCounterDisplay = ggmTanks_simpleDisplay("Byte Count: 0", nullptr, (Vec3f){.12,.45,.12})).root
    );

    for (size_t i = 0; i < n; ++i) {
        Element_addChildren(archetypeHandle,
            ggmTanks_simpleDisplay(componentNames[i], nullptr, GUI_COLOR_LIGHTGRAY1).root
        );
    }

    return (ArchetypeDisplayHandles){
        .root = archetypeHandle,
        .entityCount = entityCounterDisplay.text,
        .byteCount = byteCounterDisplay.text
    };
}
