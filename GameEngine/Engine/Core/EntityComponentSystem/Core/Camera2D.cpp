//
// Created by Stefan on 30.11.2026.
//

#include "Camera2D.hpp"

namespace ggm {
    Matrix4f Camera2D::getViewMatrix() const {
        return Matrix4f::Scale(mZoom) * Matrix4f::Translation(-mPos.x, -mPos.y, 0.0f);
    }

    Vector2f Camera2D::screenToWorld(Vector2f pos) const {
        return mPos + Vector2f{
            (pos.x - mWidth / 2.0f) / mZoom,
        (mHeight / 2.0f - pos.y) / mZoom
        };
    }

    Matrix4f Camera2D::getProjectionMatrix(float width, float height) {
        return Matrix4f::Orthographic(
            -width/2, width/2,
            -height/2, height/2,
            -1.0f, 1.0f
        );
    }

    Matrix4f Camera2D::getMatrix() const {
        return getProjectionMatrix(mWidth, mHeight) * getViewMatrix();
    }

    void Camera2D::updateScreenDims(float width, float height) {
        mWidth = width;
        mHeight =  height;
    }

    void Camera2D::moveBy(Vector2f pos) {
        mPos += pos;
    }

    void Camera2D::moveTo(Vector2f pos) {
        mPos = pos;
    }
} // ggm