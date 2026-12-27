//
// Created by Stefan on 06.09.2026.
//

#include "ScrollArea.h"

#include <assert.h>
#include <stdlib.h>

#include "GuiColors.h"
#include "Scrollbar.h"
#include "Utils/Macros/Utils.h"

typedef struct {
    ElementHandle contentArea;
    ElementHandle scrollbar;
} ScrollAreaData;

static void ScrollArea_updateScrollbar(Element* scrollArea) {
    assert(scrollArea->type == ELEMENT_TYPE_SCROLL_AREA);

    const ScrollAreaData* data = scrollArea->elementData.ptr;
    const Element* content = Element_get(data->contentArea);
    const Element* scrollbar = Element_get(data->scrollbar);

    const float sliderHeight = scrollbar->dims.worldHeight * min(1.0f, scrollArea->dims.worldHeight / content->dims.worldHeight);
    Scrollbar_setSliderHeight(scrollbar, sliderHeight);
}

static void ScrollArea_scrollbarCallback(const ScrollbarData* scrollbarData, Element* movedElement) {
    const float remainder = movedElement->dims.worldHeight - Element_get(scrollbarData->rail)->dims.worldHeight;
    movedElement->dims.pos.y = -(remainder * scrollbarData->progress);
}

ScrollArea _ScrollArea_new(ScrollAreaSettings settings, ...) {
    const ElementHandle contentArea = Element_new((ElementSettings){
        .pos = {},
        .grow = true,
        .invisible = true,
        .noLayoutContributionVertical = true,
        .posMode = POS_RELATIVE,
        .childGap = settings.childGap,
        .padding = settings.padding,
        .notSelectable = settings.notSelectable,
        .name = settings.name
    });

    const ElementHandle panel = Element_new((ElementSettings){
        .invisible = true,
        .notSelectable = true,
        .grow = true,
        .useClipping = true
    },
        contentArea
    );

    const ElementHandle scrollbar = Scrollbar_new((ScrollbarSettings){
        .railWidth = 10,
        .sliderHeight = 20,
        .onMove = ScrollArea_scrollbarCallback,
        .moveElement = contentArea,
        .sliderColor = settings.sliderColor,
        .railColor = settings.railColor
    });

    const ElementHandle frame = Element_new((ElementSettings){
        .minWidth = settings.width,
        .minHeight = settings.height,
        .color = settings.backgroundColor,
        .layoutDirection = LAYOUT_RIGHT,
        .cornerRadius = 5,
        .notSelectable = settings.notSelectable,
        .flexGrow = settings.flexGrow,
        .grow = settings.grow,
        .childGap = 5,
        .padding = {5,5,10,5}
    },
        scrollbar,
        panel
    );

    Element* scrollArea = Element_get(frame);
    scrollArea->type = ELEMENT_TYPE_SCROLL_AREA;
    scrollArea->callbacks.onLayoutUpdate = ScrollArea_updateScrollbar;

    ScrollAreaData* data = calloc(1, sizeof(ScrollAreaData));
    data->contentArea = contentArea;
    data->scrollbar = scrollbar;

    scrollArea->elementData.ptr = data;
    scrollArea->elementData.destructor = free;

    va_list args = {};
    va_start(args, settings);

    Element_addChildElements_vaList(contentArea, args);

    va_end(args);

    return (ScrollArea){
        .root = frame,
        .contentArea = contentArea
    };
}

void ScrollArea_appendElement(const ScrollArea* scrollArea, ElementHandle handle) {
    Element_addChildren(scrollArea->contentArea, handle);
}
