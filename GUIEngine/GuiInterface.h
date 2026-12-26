//
// Created by Stefan on 27.02.2026.
//

#pragma once
#include "GUI/GuiElement/ElementHandle.h"
#ifdef __cplusplus
extern "C" {
#endif
#include "GuiDefines.h"
#include "GuiTypes.h"
#include <stdint.h>
#include <stddef.h>

typedef struct {
    GLFWkeyfun keyCallback;
    GLFWcharfun charCallback;
    GLFWcursorposfun cursorPositionCallback;
    GLFWframebuffersizefun resizeCallback;
    GLFWwindowrefreshfun refreshCallback;
} GUI_callbackFunctions;

typedef void (*GUI_onKeyPressAction)(int key, int scancode, int action, int mods);

    void gui_init(GLFWwindow* window, int width, int height, void (*generateGUI)(ElementHandle guiRoot));

    void gui_update();
    void gui_render();

    void gui_add(ElementHandle handle);
    void gui_addTo(ElementHandle parent, ElementHandle handle);

    void _gui_addTextures(char* first, ...);
    #define gui_addTextures(...) _gui_addTextures(__VA_ARGS__, nullptr)
    void gui_setTexture(Element* e, const char* name);

    ElementHandle* gui_get(const char* name);

    ElementHandle gui_getRoot();

    void gui_charCallback(GLFWwindow*, unsigned int codepoint);
    void gui_keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    void gui_cursorPositionCallback(GLFWwindow* window, double xPos, double yPos);
    void gui_resizeCallback(GLFWwindow *window, int width, int height);
    void gui_refreshCallback(GLFWwindow* window);

    void gui_setActive(ElementHandle handle, bool b);
    void gui_toggleVisible(ElementHandle handle);

    void gui_setText(ElementHandle handle, const char* text);

    void gui_setTextF(ElementHandle handle, const char* fmt, ...);

    void gui_getText(ElementHandle handle, char buff[], size_t maxSize);

    void gui_setColor(ElementHandle handle, float r, float g, float b);
    void gui_resetColor(ElementHandle handle);
    void gui_setCornerRadius(ElementHandle handle, int radius);

    bool gui_isActive(ElementHandle handle);
    bool gui_wasClicked(ElementHandle handle);
    bool gui_wasContentChanged(ElementHandle handle);

    void gui_delete(ElementHandle handle);

    void gui_onKeyPressCallback(GUI_onKeyPressAction action);

    void Engine_loop(void (*generateGUI)(ElementHandle guiRoot));
#ifdef __cplusplus
}
#endif
