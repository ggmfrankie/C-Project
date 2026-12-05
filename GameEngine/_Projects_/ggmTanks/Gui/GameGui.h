//
// Created by Stefan on 07.11.2026.
//

#pragma once
#ifdef __cplusplus
extern "C" {
#endif
#include "GUIEngine/GuiInterface.h"

void ggmTanks_createDebugMenu(Element* root);

typedef struct {
    ElementHandle parent;
    ElementHandle entityCount;
} ArchetypeDisplayHandles;

ArchetypeDisplayHandles ggmTanks_createNewArchetypeDisplay(size_t n, const char* componentNames[static n]);

#ifdef __cplusplus
}
#endif