//
// Created by Stefan on 07.11.2026.
//

#pragma once
#ifdef __cplusplus
extern "C" {
#endif
#include "GUIEngine/GuiInterface.h"

void ggmTanks_createDebugMenu(ElementHandle root);

typedef struct {
    ElementHandle root;
    ElementHandle entityCount;
    ElementHandle byteCount;
} ArchetypeDisplayHandles;

ArchetypeDisplayHandles ggmTanks_createNewArchetypeDisplay(size_t n, const char* componentNames[]);

#ifdef __cplusplus
}
#endif