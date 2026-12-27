//
// Created by Stefan on 26.12.2026.
//

#include "ArchetypeDisplay.hpp"

#include "Debug/Assert.hpp"
#include "Debug/Logger.hpp"
#include "GUI/GuiElement/GuiElement.h"
#include "Utils/Logging/Logging.h"
#include "_Projects_/ggmTanks/Gui/GameGui.h"

namespace ggmTanks {
    ArchetypeDisplay::ArchetypeDisplay(ElementHandle parent, const ArchetypeDisplayHandles& handles) :
        GuiElement(parent, handles.root),
        mEntityCount([&] {
            ASSERT_(handles.entityCount.ID != ElementHandle_NULL.ID);
            return handles.entityCount;
        }()),
        mByteCount([&] {
            ASSERT_(handles.byteCount.ID != ElementHandle_NULL.ID);
            return handles.byteCount;
        }())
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

    ArchetypeDisplay::ArchetypeDisplay(ArchetypeDisplay&& other) noexcept :
        GuiElement(std::move(other)),
        mEntityCount(std::exchange(other.mEntityCount, ElementHandle_NULL)),
        mByteCount(std::exchange(other.mByteCount, ElementHandle_NULL))
    {}

    void ArchetypeDisplay::setEntityCount(ggm::u64 count) const {
        ASSERT_(mEntityCount.ID != ElementHandle_NULL.ID);
        ggm::Logger::debug({"Setting count to {} CounterID = {}", count, mEntityCount.ID});
        gui_setTextF(mEntityCount, "Active Elements: %zu", count);
    }

    void ArchetypeDisplay::setByteCount(ggm::u64 count) const {
        gui_setTextF(mByteCount, "Byte Count: %zu", count);
    }
} // ggmTanks