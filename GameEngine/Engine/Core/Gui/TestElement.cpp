//
// Created by Stefan on 24.12.2026.
//

#include "TestElement.hpp"

#include "GuiColors.h"
#include "GUI/GuiElement/GuiElement.h"

namespace ggm {
    TestElement::TestElement() : GuiElement([] {
        return Element_new((ElementSettings){
            .pos = {200, 200},
            .posMode = POS_RELATIVE,
            .minWidth = 200,
            .minHeight = 200,
            .color = GUI_COLOR_AZURE,
            .draggable = true,
        });
    }()) {}
} // ggm