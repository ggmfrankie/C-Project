//
// Created by Stefan on 24.12.2026.
//


#include "GuiElement.hpp"

#include <utility>

namespace ggm {
    GuiElement::GuiElement(ElementHandle handle) :
        mHandle([=]{gui_add(handle); return handle;}())
    {}

    GuiElement::GuiElement(ElementHandle parent, ElementHandle handle) :
        mHandle([=]{gui_addTo(parent, handle); return handle;}())
    {}

    GuiElement::GuiElement(GuiElement&& other) noexcept :
        mHandle(std::exchange(other.mHandle, ElementHandle_NULL))
    {}

    GuiElement::~GuiElement() {
        if (mHandle.ID != ElementHandle_NULL.ID) gui_delete(mHandle);
    }

    ElementHandle GuiElement::getHandle() const {
        return mHandle;
    }

    auto GuiElement::operator<=>(const GuiElement& other) const {
        return mHandle.ID <=> other.mHandle.ID;
    }

    bool GuiElement::operator==(const GuiElement& other) const {
        return mHandle.ID == other.mHandle.ID;
    }
} // ggm