//
// Created by Stefan on 26.12.2026.
//

#pragma once
#include "Engine/Core/Gui/GuiElement.hpp"
#include <span>

#include "_Projects_/ggmTanks/Gui/GameGui.h"

namespace ggmTanks {
    class ArchetypeDisplay : public ggm::GuiElement {

        ElementHandle mEntityCount {};

        ArchetypeDisplay(ElementHandle parent, ArchetypeDisplayHandles handles);

    public:
        GUI_ELEMENT_DEFAULTS(ArchetypeDisplay)

        explicit ArchetypeDisplay(std::span<const char*> names);
    };
} // ggmTanks
