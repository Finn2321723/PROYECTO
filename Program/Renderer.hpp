#pragma once

#include <cstdint>
#include <vector>

namespace GameEngine {

/**
 * Renderizador por software sobre un búfer RGBA de 32 bits.
 * Permite dibujar píxeles, rectángulos, círculos y sprites pixel-art
 * que luego el navegador transfiere directamente al <canvas>.
 */
class Renderer {
public:
    Renderer(int width, int height);

    int width() const { return width_; }
    int height() const { return height_; }
    const uint32_t* data() const { return buffer_.data(); }

    static constexpr uint32_t rgba(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) {
        return (static_cast<uint32_t>(a) << 24) |
               (static_cast<uint32_t>(b) << 16) |
               (static_cast<uint32_t>(g) << 8) |
               static_cast<uint32_t>(r);
    }

    void clear(uint32_t color);
    void setPixel(int x, int y, uint32_t color);
    void blendPixel(int x, int y, uint32_t color);
    void drawRect(int x, int y, int w, int h, uint32_t color);
    void drawRectOutline(int x, int y, int w, int h, int thickness, uint32_t color);
    void drawCircleOutline(int cx, int cy, int radius, int thickness, uint32_t color);
    void drawBitmap(int x, int y, int scale, const uint8_t* bitmap, int bw, int bh, const uint32_t* palette, bool flipX = false);
    void drawBitmapWithOutline(int x, int y, int scale, const uint8_t* bitmap, int bw, int bh, const uint32_t* palette, uint32_t outlineColor, bool flipX = false);
    void drawRgbaSprite(int x, int y, const uint32_t* pixels, int w, int h);

private:
    int width_;
    int height_;
    std::vector<uint32_t> buffer_;
};

} // namespace GameEngine
