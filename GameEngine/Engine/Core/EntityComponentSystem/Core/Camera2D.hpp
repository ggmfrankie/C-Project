//
// Created by Stefan on 30.11.2026.
//

#pragma once
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"

namespace ggm {
    class Camera2D {
        Vector2f mPos {};

        float mZoom = 1.0f;

        float mWidth = 0;
        float mHeight = 0;

        Matrix4f getViewMatrix() const;

        static Matrix4f getProjectionMatrix(float width, float height);

    public:
        Camera2D() = default;

        Matrix4f getMatrix() const;
        Vector2f screenToWorld(Vector2f pos) const;

        void updateScreenDims(float width, float height);

        void moveBy(Vector2f pos);
        void moveTo(Vector2f pos);
    };
} // ggm
