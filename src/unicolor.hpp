#pragma once

#if __has_include(<raylib.h>)
    #include <raylib.h>
    #define UNI_HAS_RAYLIB
#endif

#if __has_include(<imgui.h>)
    #include <imgui.h>
    #define UNI_HAS_IMGUI
#endif

namespace uni {

struct Color {
    float r = 1.0f;
    float g = 1.0f;
    float b = 1.0f;
    float a = 1.0f;

    constexpr Color() = default;

    constexpr operator float*() {
        return &r;
    }

    constexpr operator const float*() const {
        return &r;
    }

    constexpr Color(float r, float g, float b, float a = 1.0f)
        : r(r), g(g), b(b), a(a) {}

    // --------------------------------------------------------
    // 0-255 constructor
    // --------------------------------------------------------

    static constexpr Color rgba(
        unsigned char r,
        unsigned char g,
        unsigned char b,
        unsigned char a = 255
    ) {
        return {
            r / 255.0f,
            g / 255.0f,
            b / 255.0f,
            a / 255.0f
        };
    }

    // --------------------------------------------------------
    // Raylib
    // --------------------------------------------------------

#ifdef UNI_HAS_RAYLIB

    constexpr Color(const ::Color& c)
        : r(c.r / 255.0f),
          g(c.g / 255.0f),
          b(c.b / 255.0f),
          a(c.a / 255.0f) {}

    constexpr Color& operator=(const ::Color& c) {
        r = c.r / 255.0f;
        g = c.g / 255.0f;
        b = c.b / 255.0f;
        a = c.a / 255.0f;

        return *this;
    }

    constexpr operator ::Color() const {
        return {
            static_cast<unsigned char>(r * 255.0f),
            static_cast<unsigned char>(g * 255.0f),
            static_cast<unsigned char>(b * 255.0f),
            static_cast<unsigned char>(a * 255.0f)
        };
    }

#endif

    // --------------------------------------------------------
    // ImGui
    // --------------------------------------------------------

#ifdef UNI_HAS_IMGUI

    constexpr Color(const ImVec4& c)
        : r(c.x),
          g(c.y),
          b(c.z),
          a(c.w) {}

    constexpr Color& operator=(const ImVec4& c) {
        r = c.x;
        g = c.y;
        b = c.z;
        a = c.w;

        return *this;
    }

    constexpr operator ImVec4() const {
        return {r, g, b, a};
    }

#endif

    // --------------------------------------------------------
    // Arithmetic
    // --------------------------------------------------------

    constexpr Color operator+(const Color& c) const {
        return {
            r + c.r,
            g + c.g,
            b + c.b,
            a + c.a
        };
    }

    constexpr Color operator-(const Color& c) const {
        return {
            r - c.r,
            g - c.g,
            b - c.b,
            a - c.a
        };
    }

    constexpr Color operator*(float value) const {
        return {
            r * value,
            g * value,
            b * value,
            a * value
        };
    }

    constexpr Color operator/(float value) const {
        return {
            r / value,
            g / value,
            b / value,
            a / value
        };
    }

    constexpr Color& operator+=(const Color& c) {
        r += c.r;
        g += c.g;
        b += c.b;
        a += c.a;

        return *this;
    }

    constexpr Color& operator-=(const Color& c) {
        r -= c.r;
        g -= c.g;
        b -= c.b;
        a -= c.a;

        return *this;
    }

    constexpr Color& operator*=(float value) {
        r *= value;
        g *= value;
        b *= value;
        a *= value;

        return *this;
    }

    constexpr Color& operator/=(float value) {
        r /= value;
        g /= value;
        b /= value;
        a /= value;

        return *this;
    }

    constexpr bool operator==(const Color&) const = default;

    constexpr bool operator!=(const Color&) const = default;
};

} // namespace uni
