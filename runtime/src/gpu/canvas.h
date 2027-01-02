#pragma once
#include <cstdint>
#include <string>
#include <vector>
struct TextSize { float w = 0, h = 0; };
enum class Face { regular, bold, narrow_bold, condensed, condensed_bold };
static inline TextSize text_measure(Face, float, const std::wstring&) { return {}; }
struct Canvas {
    std::vector<uint8_t> px;
    Canvas(int w, int h) : px((size_t)w * h * 4, 0) {}
    void text(Face, float, float, float, const std::wstring&, uint32_t) {}
    void rect(float, float, float, float, uint32_t) {}
    void box(float, float, float, float, uint32_t, float = 1.0f) {}
    void fill(uint32_t) {}
};
