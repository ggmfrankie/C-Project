//
// Created by Stefan on 24.12.2026.
//

#pragma once

#include "GuiInterface.h"
#include <algorithm>

namespace ggm {
    class GuiElement {
        ElementHandle mHandle;

    protected:
        explicit GuiElement(ElementHandle handle);
        GuiElement(ElementHandle parent, ElementHandle handle);

    public:
        GuiElement(const GuiElement&) = delete;
        GuiElement(GuiElement&& other) noexcept;

        ~GuiElement();

        ElementHandle getHandle() const;

        auto operator<=>(const GuiElement& other) const;

        bool operator==(const GuiElement& other) const;
    };
} // ggm

#define GUI_ELEMENT_DEFAULTS(pName)\
    pName(pName&& other) noexcept : GuiElement(std::move(other)) {}\
    pName(const pName&) = delete;\
