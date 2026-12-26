//
// Created by Stefan on 26.12.2026.
//

#include "ArchetypeDisplay.hpp"

#include "Debug/Assert.hpp"
#include "GUI/GuiElement/GuiElement.h"
#include "_Projects_/ggmTanks/Gui/GameGui.h"

namespace ggmTanks {
    ArchetypeDisplay::ArchetypeDisplay(ElementHandle parent, ArchetypeDisplayHandles handles) :
        GuiElement(parent, handles.root),
        mEntityCount(handles.entityCount)
    {}

    ArchetypeDisplay::ArchetypeDisplay(std::span<const char*> names) :
        ArchetypeDisplay(
            [] {
                 const ElementHandle* it = Element_getElement("debug_stats");
                 ggm::Assert::check(it, {"Parent 'debug_stats' screen is missing"});
                 return *it;
             }(),
            ggmTanks_createNewArchetypeDisplay(names.size(), names.data())
        )
    {}
} // ggmTanks