#pragma once

// ============================================================
// Optional Raylib support
// ============================================================

#if __has_include(<raylib.h>)
    #include <raylib.h>
    #define UNI_HAS_RAYLIB
#endif

// ============================================================
// Optional ImGui support
// ============================================================

#if __has_include(<imgui.h>)
    #include <imgui.h>
    #define UNI_HAS_IMGUI
#endif

namespace uni {

// ============================================================
// Vec2
// ============================================================

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    constexpr Vec2() = default;

    constexpr Vec2(float x, float y)
        : x(x), y(y) {}

#ifdef UNI_HAS_RAYLIB

    constexpr Vec2(const Vector2& v)
        : x(v.x), y(v.y) {}

    constexpr Vec2& operator=(const Vector2& v) {
        x = v.x;
        y = v.y;
        return *this;
    }

    constexpr operator Vector2() const {
        return {x, y};
    }

#endif

#ifdef UNI_HAS_IMGUI

    constexpr Vec2(const ImVec2& v)
        : x(v.x), y(v.y) {}

    constexpr Vec2& operator=(const ImVec2& v) {
        x = v.x;
        y = v.y;
        return *this;
    }

    constexpr operator ImVec2() const {
        return {x, y};
    }

#endif

    constexpr Vec2 operator+(const Vec2& v) const {
        return {x + v.x, y + v.y};
    }

    constexpr Vec2 operator-(const Vec2& v) const {
        return {x - v.x, y - v.y};
    }

    constexpr Vec2 operator*(float s) const {
        return {x * s, y * s};
    }

    constexpr Vec2 operator/(float s) const {
        return {x / s, y / s};
    }

    constexpr Vec2& operator+=(const Vec2& v) {
        x += v.x;
        y += v.y;
        return *this;
    }

    constexpr Vec2& operator-=(const Vec2& v) {
        x -= v.x;
        y -= v.y;
        return *this;
    }

    constexpr Vec2& operator*=(float s) {
        x *= s;
        y *= s;
        return *this;
    }

    constexpr Vec2& operator/=(float s) {
        x /= s;
        y /= s;
        return *this;
    }

    constexpr Vec2 operator-() const {
        return {-x, -y};
    }

    constexpr bool operator==(const Vec2&) const = default;
};

// ============================================================
// Vec3
// ============================================================

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    constexpr Vec3() = default;

    constexpr Vec3(float x, float y, float z)
        : x(x), y(y), z(z) {}

#ifdef UNI_HAS_RAYLIB

    constexpr Vec3(const Vector3& v)
        : x(v.x), y(v.y), z(v.z) {}

    constexpr Vec3& operator=(const Vector3& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    constexpr operator Vector3() const {
        return {x, y, z};
    }

#endif

    constexpr Vec3 operator+(const Vec3& v) const {
        return {x + v.x, y + v.y, z + v.z};
    }

    constexpr Vec3 operator-(const Vec3& v) const {
        return {x - v.x, y - v.y, z - v.z};
    }

    constexpr Vec3 operator*(float s) const {
        return {x * s, y * s, z * s};
    }

    constexpr Vec3 operator/(float s) const {
        return {x / s, y / s, z / s};
    }

    constexpr Vec3& operator+=(const Vec3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    constexpr Vec3& operator-=(const Vec3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }

    constexpr Vec3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    constexpr Vec3& operator/=(float s) {
        x /= s;
        y /= s;
        z /= s;
        return *this;
    }

    constexpr Vec3 operator-() const {
        return {-x, -y, -z};
    }

    constexpr bool operator==(const Vec3&) const = default;
};

// ============================================================
// Vec4
// ============================================================

struct Vec4 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    float w = 0.0f;

    constexpr Vec4() = default;

    constexpr Vec4(float x, float y, float z, float w)
        : x(x), y(y), z(z), w(w) {}

#ifdef UNI_HAS_RAYLIB

    constexpr Vec4(const Vector4& v)
        : x(v.x), y(v.y), z(v.z), w(v.w) {}

    constexpr Vec4& operator=(const Vector4& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
        return *this;
    }

    constexpr operator Vector4() const {
        return {x, y, z, w};
    }

#endif

#ifdef UNI_HAS_IMGUI

    constexpr Vec4(const ImVec4& v)
        : x(v.x), y(v.y), z(v.z), w(v.w) {}

    constexpr Vec4& operator=(const ImVec4& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
        return *this;
    }

    constexpr operator ImVec4() const {
        return {x, y, z, w};
    }

#endif

    constexpr Vec4 operator+(const Vec4& v) const {
        return {x + v.x, y + v.y, z + v.z, w + v.w};
    }

    constexpr Vec4 operator-(const Vec4& v) const {
        return {x - v.x, y - v.y, z - v.z, w - v.w};
    }

    constexpr Vec4 operator*(float s) const {
        return {x * s, y * s, z * s, w * s};
    }

    constexpr Vec4 operator/(float s) const {
        return {x / s, y / s, z / s, w / s};
    }

    constexpr Vec4& operator+=(const Vec4& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        w += v.w;
        return *this;
    }

    constexpr Vec4& operator-=(const Vec4& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        w -= v.w;
        return *this;
    }

    constexpr Vec4& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        w *= s;
        return *this;
    }

    constexpr Vec4& operator/=(float s) {
        x /= s;
        y /= s;
        z /= s;
        w /= s;
        return *this;
    }

    constexpr Vec4 operator-() const {
        return {-x, -y, -z, -w};
    }

    constexpr bool operator==(const Vec4&) const = default;
};

} // namespace uni
