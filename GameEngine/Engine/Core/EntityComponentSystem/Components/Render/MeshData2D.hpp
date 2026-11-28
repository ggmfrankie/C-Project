//
// Created by Stefan on 26.10.2026.
//

#pragma once
#include "Utils/DataStorage/ArrayList.hpp"

#include "Math/Vector.hpp"

namespace ggm {
    struct MeshData2D {
        ArrayList<Vector2f> vertices;
        ArrayList<Vector2f> uvs;
        ArrayList<int> indices;
    };
}
