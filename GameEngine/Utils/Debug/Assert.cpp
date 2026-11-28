//
// Created by Stefan on 24.10.2026.
//

#include "Assert.hpp"

#include <filesystem>
#include <iostream>

#include "glad/gl.h"
#include "GLFW/glfw3.h"

namespace ggm::Assert {


    void openGlLoaded(const std::source_location& loc) {
        check(gladLoadGL(glfwGetProcAddress) != 0, {"OpenGL was not initialized"}, loc);
    }
}
