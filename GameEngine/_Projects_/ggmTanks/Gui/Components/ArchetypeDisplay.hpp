//
// Created by Stefan on 26.12.2026.
//

#pragma once
#include "Engine/Core/Gui/GuiElement.hpp"
#include <span>

#include "ggmdef.hpp"
#include "_Projects_/ggmTanks/Gui/GameGui.h"

namespace ggmTanks {
    class ArchetypeDisplay : public ggm::GuiElement {

        ElementHandle mEntityCount;
        ElementHandle mByteCount;

        ArchetypeDisplay(ElementHandle parent, const ArchetypeDisplayHandles& handles);

    public:
        explicit ArchetypeDisplay(std::span<const char*> names);
        ArchetypeDisplay(ArchetypeDisplay&& other) noexcept;

        ArchetypeDisplay(const ArchetypeDisplay& other) = delete;

        void setEntityCount(ggm::u64 count) const;
        void setByteCount(ggm::u64 count) const;
    };
} // ggmTanks
