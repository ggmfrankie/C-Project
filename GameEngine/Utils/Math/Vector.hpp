//
// Created by ertls on 17.02.2026.
//
#pragma once

#include <cmath>
#include <iostream>
#include <format>

namespace ggm {
    struct Vector3f {
        constexpr Vector3f(const float x, const float y, const float z):
            x(x),
            y(y),
            z(z)
        {}

        Vector3f() = default;

        constexpr Vector3f operator-() const noexcept {
            return {-x, -y, -z};
        }

        constexpr Vector3f operator+(const Vector3f& v) const {
            return {v.x + x, v.y + y, v.z + z};
        }

        constexpr void operator+=(const Vector3f& v) {
            x += v.x; y += v.y; z += v.z;
        }

        constexpr void operator-=(const Vector3f& v) {
            x -= v.x; y -= v.y; z -= v.z;
        }

        constexpr Vector3f operator-(const Vector3f& v) const {
            return {x-v.x, y-v.y, z-v.z};
        }

        constexpr Vector3f operator*(const float factor) const {
            return {x * factor, y * factor, z * factor};
        }

        constexpr void operator*=(const float factor){
            x *= factor; y *= factor; z *= factor;
        }
        bool operator==(const Vector3f& other) const noexcept {
            return x == other.x && y == other.y && z == other.z;
        }

        [[nodiscard]] constexpr float dot(const Vector3f& v) const {
            return v.x*x + v.y*y + v.z*z;
        }

        [[nodiscard]] constexpr Vector3f cross(const Vector3f& v) const {
            return {
                y * v.z - z * v.y,
                z * v.x - x * v.z,
                x * v.y - y * v.x
            };
        }

        constexpr Vector3f operator/(const float len) const {
            return {x / len, y / len, z / len};
        }

        static constexpr Vector3f normalize(const Vector3f& v) {
            const float len = std::sqrt(v.x*v.x + v.y*v.y + v.z*v.z);

            if (len == 0) return Vector3f{0,0,0};

            return Vector3f{v.x/len, v.y/len, v.z/len};
        }

        [[nodiscard]] constexpr Vector3f normalize() const {
            const float len = std::sqrt(x*x + y*y + z*z);

            if (len == 0) return Vector3f{0,0,0};

            return Vector3f{x/len, y/len, z/len};
        }

        [[nodiscard]] constexpr float length() const noexcept {
            return std::sqrt(x*x + y*y + z*z);
        }

        float x;
        float y;
        float z;
    };

    inline std::ostream& operator<<(std::ostream& os, const Vector3f& v) {
        os << "(" << v.x << ", " << v.y << ", " << v.z << ")";
        return os;
    }

    struct Vector4f {
        constexpr Vector4f(const float x, const float y, const float z, float w):
            x(x),
            y(y),
            z(z),
            w(w)
        {}

        constexpr Vector4f(const Vector3f& v, const float w):
            x(v.x),
            y(v.y),
            z(v.z),
            w(w)
        {}

        constexpr Vector4f() = default;
        constexpr ~Vector4f() = default;

        constexpr Vector4f& operator=(const Vector4f& other) = default;

        constexpr Vector4f operator-() const noexcept {
            return {-x, -y, -z, -w};
        }

        constexpr Vector4f operator+(const Vector4f& v) const {
            return {v.x + x, v.y + y, v.z + z, v.w + w};
        }

        constexpr Vector4f operator-(const Vector4f& v) const {
            return {x-v.x, y-v.y, z-v.z, w-v.w};
        }
        constexpr Vector4f operator*(const float factor) const {
            return {x * factor, y * factor, z * factor, w * factor};
        }

        [[nodiscard]] constexpr float length() const {
            return std::sqrt(x*x + y*y + z*z + w*w);
        }

        [[nodiscard]] constexpr float dot(const Vector4f& o) const {
            return o.x * x + o.y * y + o.z * z + o.w * w;
        }

        [[nodiscard]] constexpr Vector4f normalize() const {
            const float len = this->length();

            if (len == 0) return Vector4f{0,0,0,0};

            return Vector4f{x/len, y/len, z/len, w/len};
        }

        [[nodiscard]] constexpr Vector3f xyz() const noexcept {
            return {x, y, z};
        }

        static constexpr Vector4f normalize(const Vector4f& v) {
            const float len = v.length();

            if (len == 0) return Vector4f{0,0,0,0};

            return Vector4f{v.x/len, v.y/len, v.z/len, v.w/len};
        }

        float x;
        float y;
        float z;
        float w;
    };

    struct Vector2f {
        float x = 0;
        float y = 0;

        constexpr auto operator<=>(const Vector2f&) const = default;

        constexpr Vector2f operator-(const Vector2f& v) const {
            return {x-v.x, y-v.y};
        }

        constexpr Vector2f operator*(float f) const {
            return {x * f, y * f};
        }

        friend constexpr Vector2f operator*(float f, const Vector2f & v) {
            return {v.x * f, v.y * f};
        }

        constexpr Vector2f operator/(float f) const {
            return {x / f, y / f};
        }

        constexpr Vector2f& operator*=(float f) {
            x *= f;
            y *= f;
            return *this;
        }

        constexpr Vector2f& operator+=(float f) {
            x += f;
            y += f;
            return *this;
        }

        constexpr Vector2f& operator+=(const Vector2f& f) {
            x += f.x;
            y += f.y;
            return *this;
        }

        Vector2f &operator-=(const Vector2f & f) {
            x -= f.x;
            y -= f.y;
            return *this;
        }

        constexpr Vector2f operator-() const noexcept {
            return {-x, -y};
        }

        [[nodiscard]] constexpr float dot(const Vector2f& other) const {
            return x * other.x + y * other.y;
        }

        [[nodiscard]] constexpr float length() const {
            return std::sqrt(x*x +y*y);
        }

        [[nodiscard]] constexpr float lengthSquared() const {
            return (x*x +y*y);
        }

        [[nodiscard]] constexpr Vector2f normalize() const {
            if (const float len = length(); len > 0.0f)
                return *this / len;
            return {0.0f, 0.0f};
        }

        constexpr Vector2f operator+(const Vector2f& v) const {
            return {x + v.x, y + v.y};
        }

        friend std::ostream& operator<<(std::ostream& os, const Vector2f& v) {
            os << "{ " << v.x << ", " << v.y << " }";
            return os;
        }

        constexpr Vector2f operator-(float n) const {
            return {x - n, y - n};
        }
    };

    namespace Math {
        [[nodiscard]] static constexpr float dot(const Vector2f& v1, const Vector2f& v2) {
            return v1.x * v2.x + v1.y * v2.y;
        }

        [[nodiscard]] static constexpr float cross(const Vector2f& v1, const Vector2f& v2) {
            return v1.x * v2.y - v1.y * v2.x;
        }

        [[nodiscard]] static constexpr float distance(const Vector2f& v1, const Vector2f& v2) {
            return (v2 - v1).length();
        }

        [[nodiscard]] static constexpr float distanceSquared(const Vector2f& v1, const Vector2f& v2) {
            return (v2 - v1).lengthSquared();
        }
    }
}

template<>
struct std::formatter<ggm::Vector2f> : std::formatter<std::string> {
    static auto format(const ggm::Vector2f& v, std::format_context& ctx) {
        return std::format_to(ctx.out(), "({}, {})", v.x, v.y);
    }
};

template <>
        struct std::hash<ggm::Vector3f> {
    size_t operator()(const ggm::Vector3f& v) const noexcept {
        size_t h1 = std::hash<float>{}(v.x);
        size_t h2 = std::hash<float>{}(v.y);
        size_t h3 = std::hash<float>{}(v.z);

        size_t seed = h1;
        seed ^= h2 + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        seed ^= h3 + 0x9e3779b9 + (seed << 6) + (seed >> 2);

        return seed;
    }
};