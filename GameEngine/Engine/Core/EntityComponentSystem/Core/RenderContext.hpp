//
// Created by Stefan on 16.10.2026.
//

#pragma once
#include "Camera2D.hpp"

namespace ggm {
    struct RenderContext {
        Camera2D& camera;
        int width = 0;
        int height = 0;
    };
}
