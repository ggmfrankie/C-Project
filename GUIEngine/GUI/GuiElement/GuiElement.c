//
// Created by Stefan on 28.10.2025.
//

#include "GuiElement.h"

#include <float.h>
#include <limits.h>
#include <pthread.h>
#include <stdarg.h>
#include "CallbackHelper.h"
#include "../Engine.h"
#include "../Drawing/Mesh/Mesh.h"
#include "Utils/DataStructures/CArrayList.h"
#include "../../Utils/DataStructures/Hashing/CHashTable.h"
#include "Utils/DataStructures/CSparseSet.h"

static SparseSet gElements;

typedef struct {
    const char* key;
    ElementHandle value;
} ElementStringReference;

static ElementStringReference* gmElements;

bool Element_isNullHandle(ElementHandle handle) {
    return handle.ID == ElementHandle_NULL.ID;
}

void Element_init() {
    constexpr int INIT_CAPACITY = 512;
    Log_info("Initializing element storage");
    Log_debug("SparseSet capacity: %i", INIT_CAPACITY);
    gElements = SparseSet_new(Element, INIT_CAPACITY);
}

static ElementHandle Element_allocateNewV2(const Vec2f pos, const int width, const int height) {
    const ssize_t id = SparseSet_add(&gElements, (Element){
        .dims = {
            .width = width,
            .height = height,
            .pos = pos,
            .worldPos = pos,
            .worldWidth = width,
            .worldHeight = height,
            .maxWidth = FLT_MAX,
            .maxHeight = FLT_MAX
        },
        .visuals = {
            .brightness = 1.0f,
        },
        .textElement = {.aCharQuads = nullptr, .scale = 1.0f},
        .flags = {.isActive = true},
        .positionMode = POS_FIT,
    });
    
    const ElementHandle handle = {.ID = id + 1}; 
    Element_get(handle)->handle = handle;
    return handle;
}

ElementHandle Element_addChildElements(ElementHandle parent, ...) {
    va_list args = {};
    va_start(args, parent);
    Element_addChildElements_vaList(parent, args);
    va_end(args);
    return parent;
}

ElementHandle Element_addChildElements_vaList(ElementHandle parentHandle, va_list args) {
    assert(parentHandle.ID != ElementHandle_NULL.ID);
    while (true) {
        const ElementHandle childHandle = va_arg(args, ElementHandle);
        if (childHandle.ID == ElementHandle_NULL.ID) break;

        Element* element = Element_get(childHandle);

        element->parentElement = parentHandle;
        Element* parent = Element_get(parentHandle);
        switch (element->positionMode) {
            case POS_FIT:
                arrPush(parent->aFlowElements, childHandle);
                break;
            case POS_RELATIVE:
                arrPush(parent->aStaticElements, childHandle);
                break;
        }
    }
    return parentHandle;
}

Element* Element_get(ElementHandle handle) {
    if (handle.ID == 0) {
        return nullptr;
    }

    return SparseSet_get(&gElements, handle.ID - 1, Element);
}

static void Element_deleteRec(ElementHandle selfHandle) {
    // First: let children delete themselves
    for arrEach(childHandle, Element_get(selfHandle)->aFlowElements) {
        Element_deleteRec(*childHandle);
    }
    for arrEach(childHandle, Element_get(selfHandle)->aStaticElements) {
        Element_deleteRec(*childHandle);
    }

    Element* self = Element_get(selfHandle);
    
    if (self->name) CHashTable_remove(gmElements, self->name);

    // Second: let parent delete all of its data
    if (self->elementData.ptr && self->elementData.destructor) self->elementData.destructor(self->elementData.ptr);
    if (self->task.userdata && self->task.needsFree) free(self->task.userdata);
    if (self->textElement.sText) strFree(&self->textElement.sText);

    arrFree(self->aFlowElements);
    arrFree(self->aStaticElements);
    arrFree(self->layoutCache.aLines);

    // Finally: remove parent form the elements
    SparseSet_remove_keepOrder(&gElements, selfHandle.ID - 1);
}

void Engine_invalidate();

// TODO: find and fix crash
void Element_delete(ElementHandle selfHandle) {
    Engine_invalidate();

    // removes itself from the parent element
    bool found = false;
    const Element* self = Element_get(selfHandle);

    ASSERT_(self, "Attempted to delete already deleted element: %zu", selfHandle.ID)

    const ElementHandle parent = self->parentElement;

    const size_t prevSize = arrLen(Element_get(parent)->aFlowElements);
    arrEraseFirstIf(flowElement, Element_get(parent)->aFlowElements, (found = flowElement->ID == selfHandle.ID));

    const size_t newSize = arrLen(Element_get(parent)->aFlowElements);

    ASSERT_(newSize == prevSize - found, "Invalid removal (found) %s: %zu and %zu", found ? "true": "false", newSize, prevSize);

    if (!found) arrEraseFirstIf(staticElement, Element_get(parent)->aStaticElements, ({staticElement->ID == selfHandle.ID;}));

    Element_deleteRec(selfHandle);
}

void Element_setOnClickCallback(Element* element, bool (*onClick)(Element* element)) {
    ASSERT_(element != nullptr);
    element->callbacks.onClick = onClick;
}

void Element_setOnHoverCallback(Element* element, bool (*onHover)(Element* element)) {
    ASSERT_(element != nullptr);
    element->callbacks.onHover = onHover;
}

void Element_setBoundingBox(Element* element, bool (*isMouseOver)(const Element *element, Vec2f mousePos)) {
    ASSERT_(element != nullptr);
    element->callbacks.isMouseOver = isMouseOver;
}

void Element_setText_ptr(Element* self, const char* text) {
    strClear(self->textElement.sText);
    strAppend_sprintf(&self->textElement.sText, text);

    self->textElement.hasText = true;
    Text_reloadTextQuads(self, INT_MAX, INT_MAX);
}

void Element_setText(ElementHandle selfHandle, const char* text) {
    Element_setText_ptr(Element_get(selfHandle), text);
}

void Element_setText_va(Element* element, const char* fmt, va_list args) {
    ASSERT_(element != nullptr);
    strClear(element->textElement.sText);
    strAppend_sprintfVa(&element->textElement.sText, fmt, args);
    va_end(args);
    element->textElement.hasText = true;
    Text_reloadTextQuads(element, INT_MAX, INT_MAX);
}

void Element_setTextF(ElementHandle selfHandle, const char* fmt, ...) {
    va_list args = {};
    va_start(args, fmt);
    Element_setText_va(Element_get(selfHandle), fmt, args);
    va_end(args);
}

void Element_setActive(ElementHandle selfHandle, const bool b) {
    Element_get(selfHandle)->flags.isActive = b;
}

void Element_toggleVisible(ElementHandle selfHandle) {
    Element* self = Element_get(selfHandle);
    self->flags.isActive = !self->flags.isActive;
}

void Element_setColor(ElementHandle selfHandle, const Vec3f color) {
    Element_get(selfHandle)->visuals.color = color;
}

void Element_getText(ElementHandle selfHandle, char buff[], size_t maxSize) {
    const Element* self = Element_get(selfHandle);

    if (!self->textElement.hasText) {
        WARNING_("Element does not have text");
        return;
    }
    snprintf(buff, maxSize, "%s", self->textElement.sText);
}

ElementHandle* Element_getElement(const char* name) {
    ASSERT_(name != nullptr);
    return CHashTable_get(gmElements, name);
}

static bool Element_isQuadBB(const Element *element, Vec2f mousePos) {
    if (mousePos.x <= element->dims.worldPos.x+element->dims.worldWidth && mousePos.x >= element->dims.worldPos.x &&
        mousePos.y <= element->dims.worldPos.y+element->dims.worldHeight && mousePos.y >= element->dims.worldPos.y) {
        return true;
    }
    return false;
}

ElementHandle createElement(ElementSettings es) {
    const ElementHandle handle = Element_allocateNewV2(es.pos, es.minWidth, es.minHeight);
    Element* lastElement = Element_get(handle);

    if (!es.notSelectable) {
        lastElement->callbacks.isMouseOver = Element_isQuadBB;
        if (es.onHover) lastElement->callbacks.onHover = es.onHover;
        if (es.onClick) {
            lastElement->callbacks.onClick = es.onClick;
            if (es.task.func) {
                lastElement->task = es.task;
                if (es.task.userdata == nullptr) lastElement->task.userdata = lastElement;
            }
        }
    }

    lastElement->visuals.color = es.color;
    lastElement->visuals.defaultColor = es.color;
    lastElement->padding = es.padding;
    lastElement->name = es.name;
    lastElement->positionMode = es.posMode;
    lastElement->childGap = es.childGap;

    lastElement->elementData.ptr = es.elementData.ptr;
    lastElement->elementData.destructor = es.elementData.destructor;

    lastElement->layoutDirection = es.layoutDirection;
    lastElement->callbacks.whileSelected = es.whileSelected;
    lastElement->callbacks.onUpdate = es.onUpdate;
    lastElement->flags.grow = es.grow;
    lastElement->visuals.transparency = es.transparency;
    lastElement->visuals.brightness = 1.0f;
    lastElement->dims.cornerRadius = es.cornerRadius;
    lastElement->dims.flexGrow = es.flexGrow;
    lastElement->flags.canBeHovered = es.canBeHovered;
    lastElement->callbacks.drawCustom = es.drawCustom;

    lastElement->flags.noLayoutContributionHorizontal = es.noLayoutContributionHorizontal;
    lastElement->flags.noLayoutContributionVertical = es.noLayoutContributionVertical;

    lastElement->flags.useClipping = es.useClipping;

    if (!es.invisible) {
        lastElement->generateMesh = Mesh_generateRoundedCorner;
    }

    if (es.draggable) {
        lastElement->callbacks.requestMove = onRequestMove_SimpleDrag;
    }

    if (es.maxWidth) {
        lastElement->dims.maxWidth = es.maxWidth;
    }

    if (es.maxHeight) {
        lastElement->dims.maxHeight = es.maxHeight;
    }

    lastElement->visuals.texture = (es.texture) ?: "White.png";

    if (es.name) {
        CHashTable_insert(gmElements, es.name, handle);
        ASSERT_(CHashTable_get(gmElements, es.name)->ID == handle.ID);
    }

    if (es.text) {
        TextElement* t = &lastElement->textElement;
        t->hasText = true;
        t->aCharQuads = nullptr;
        t->sText = strNew(32),
        t->textColor = (Vec4f){es.textColor.x, es.textColor.y, es.textColor.z, 1.0f};
        t->forceResize = true,
        t->pos = (Vec2f){};
        t->width = 0;
        t->font = Engine_getDefaultFont();
        t->scale = es.textScale ? es.textScale : 1.0f;
        Element_setText_ptr(lastElement, es.text);
        Text_reloadTextQuads(lastElement, INT_MAX, INT_MAX);
    }
    return handle;
}

ElementHandle _Element_new(ElementSettings es, ...) {
    const ElementHandle element = createElement(es);
    va_list args = {};
    va_start(args, es);
    Element_addChildElements_vaList(element, args);
    va_end(args);
    return element;
}

static ElementHandle defaultGenerator(int, int, ElementSettings es) {
    return createElement(es);
}

ElementHandle addChildrenAsGrid(const ElementSettings parentData, const ElementSettings es, const int numX, const int numY) {
    return addChildrenAsGridWithGenerator(parentData, es, numX, numY, defaultGenerator);
}

ElementHandle addChildrenAsGridWithGenerator(ElementSettings parentData, ElementSettings es, const int numX, const int numY, ElementHandle (*generateElement)(int, int, ElementSettings)) {
    ElementHandle parentHandle = createElement(parentData);
    Element* parent            = Element_get(parentHandle);
    const int childWidth       = parent->dims.width/numX;
    const int childHeight      = parent->dims.height/numY;

    es.posMode = POS_RELATIVE;
    es.minWidth = childWidth;
    es.minHeight = childHeight;

    for (int i = 0; i < numX; i++) {
        for (int ii = 0; ii < numY; ii++) {
            es.pos.x = (parentData.childGap + childWidth) * i;
            es.pos.y = (parentData.childGap + childHeight) * ii;
            Element_addChildren(parentHandle, generateElement(i, ii, es));
        }
    }
    return parentHandle;
}

void Element_printDebug(const Element* element) {
    printf("World pos is: %f, %f, Relative pos is: %f, %f\n dims = %f, %f, worldDims = %f, %f\n",
           element->dims.worldPos.x,
           element->dims.worldPos.y,
           element->dims.pos.x,
           element->dims.pos.y,
           element->dims.width,
           element->dims.height,
           element->dims.worldWidth,
           element->dims.worldWidth
    );
}