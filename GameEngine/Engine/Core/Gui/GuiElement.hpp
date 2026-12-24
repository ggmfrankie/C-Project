//
// Created by Stefan on 24.12.2026.
//

#pragma once

#include "GuiInterface.h"

namespace ggm {
    class GuiElement {
        ElementHandle mHandle;

    protected:
        explicit GuiElement(ElementHandle handle);

    public:
        GuiElement(const GuiElement&) = delete;
        GuiElement(GuiElement&& other) noexcept;

        ~GuiElement();

        auto operator<=>(const GuiElement& other) const;

        bool operator==(const GuiElement& other) const;
    };
} // ggm
