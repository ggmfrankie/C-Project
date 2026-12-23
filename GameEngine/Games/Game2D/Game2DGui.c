//
// Created by ertls on 29.05.2026.
//
#include "Game2DGui.h"

#include "GUI/GuiElement/GuiElement.h"

void generateGame2DGui(ElementHandle guiRoot) {
    Element_addChildren(guiRoot,
            Element_new((ElementSettings){
                .text = "Heloowow",
                .padding = {4,4,4,4},
                .color = {.9, .4, 0}
            },
                Element_new((ElementSettings){
                    .text = "Heloowow",
                    .padding = {4,4,4,4},
                    .color = {.9, .4, 0}
                }),
                Element_new((ElementSettings){
                    .text = "Heloowow",
                    .padding = {4,4,4,4},
                    .color = {.9, .4, 0}
                })
            )
    );
}
