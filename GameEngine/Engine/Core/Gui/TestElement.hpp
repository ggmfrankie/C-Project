//
// Created by Stefan on 24.12.2026.
//

#pragma once
#include <utility>

#include "GuiElement.hpp"

namespace ggm {
    class TestElement : public GuiElement {
    public:
        TestElement();
        TestElement(TestElement&& other) noexcept : GuiElement(std::move(other)) {}
        TestElement(const TestElement&) = delete;
    };
} // ggm
