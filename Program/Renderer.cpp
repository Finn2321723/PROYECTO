#include "Renderer.hpp"

#include <algorithm>
#include <cmath>

namespace GameEngine {

Renderer::Renderer(int width, int height)
    : width_(width), height_(height), buffer_(static_cast<size_t>(width * height), 0xFF000000u) {}

void Renderer::clear(uint32_t color) {
    std::fill(buffer_.begin(), buffer_.end(), color);
}

void Renderer::setPixel(int x, int y, uint32_t color) {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) {
        return;
    }
    buffer_[static_cast<size_t>(y * width_ + x)] = color;
}

void Renderer::blendPixel(int x, int y, uint32_t color) {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) {
        return;
    }
    const uint8_t srcA = static_cast<uint8_t>((color >> 24) & 0xFF);
    if (srcA == 0) {
        return;
    }
    if (srcA == 255) {
        buffer_[static_cast<size_t>(y * width_ + x)] = color;
        return;
    }

    const uint32_t dst = buffer_[static_cast<size_t>(y * width_ + x)];
    const uint8_t dstA = static_cast<uint8_t>((dst >> 24) & 0xFF);
    if (dstA == 0) {
        buffer_[static_cast<size_t>(y * width_ + x)] = color;
        return;
    }

    const uint32_t invA = 255u - srcA;
    const uint32_t outA = srcA + (dstA * invA) / 255u;

    const uint32_t srcR = color & 0xFFu;
    const uint32_t srcG = (color >> 8) & 0xFFu;
    const uint32_t srcB = (color >> 16) & 0xFFu;

    const uint32_t dstR = dst & 0xFFu;
    const uint32_t dstG = (dst >> 8) & 0xFFu;
    const uint32_t dstB = (dst >> 16) & 0xFFu;

    const uint32_t dstWeight = (dstA * invA) / 255u;
    const uint8_t outR = static_cast<uint8_t>((srcR * srcA + dstR * dstWeight) / outA);
    const uint8_t outG = static_cast<uint8_t>((srcG * srcA + dstG * dstWeight) / outA);
    const uint8_t outB = static_cast<uint8_t>((srcB * srcA + dstB * dstWeight) / outA);

    buffer_[static_cast<size_t>(y * width_ + x)] = rgba(outR, outG, outB, static_cast<uint8_t>(outA));
}

void Renderer::drawRect(int x, int y, int w, int h, uint32_t color) {
    const int x0 = std::max(0, x);
    const int y0 = std::max(0, y);
    const int x1 = std::min(width_, x + w);
    const int y1 = std::min(height_, y + h);

    for (int py = y0; py < y1; ++py) {
        for (int px = x0; px < x1; ++px) {
            blendPixel(px, py, color);
        }
    }
}

void Renderer::drawRectOutline(int x, int y, int w, int h, int thickness, uint32_t color) {
    if (thickness <= 0 || w <= 0 || h <= 0) {
        return;
    }
    drawRect(x, y, w, thickness, color);
    drawRect(x, y + h - thickness, w, thickness, color);
    drawRect(x, y, thickness, h, color);
    drawRect(x + w - thickness, y, thickness, h, color);
}

void Renderer::drawCircleOutline(int cx, int cy, int radius, int thickness, uint32_t color) {
    if (radius <= 0 || thickness <= 0) {
        return;
    }

    const int outer = radius;
    const int inner = std::max(0, radius - thickness);
    const int outerSq = outer * outer;
    const int innerSq = inner * inner;

    for (int dy = -outer; dy <= outer; ++dy) {
        for (int dx = -outer; dx <= outer; ++dx) {
            const int distSq = dx * dx + dy * dy;
            if (distSq <= outerSq && distSq >= innerSq) {
                blendPixel(cx + dx, cy + dy, color);
            }
        }
    }
}

void Renderer::drawBitmap(int x, int y, int scale, const uint8_t* bitmap, int bw, int bh, const uint32_t* palette, bool flipX) {
    if (!bitmap || !palette || scale <= 0) {
        return;
    }

    for (int row = 0; row < bh; ++row) {
        for (int col = 0; col < bw; ++col) {
            const int srcCol = flipX ? (bw - 1 - col) : col;
            const uint8_t colorIndex = bitmap[row * bw + srcCol];
            if (colorIndex == 0) {
                continue; // 0 es transparente
            }
            const uint32_t color = palette[colorIndex];
            drawRect(x + col * scale, y + row * scale, scale, scale, color);
        }
    }
}

void Renderer::drawBitmapWithOutline(int x, int y, int scale, const uint8_t* bitmap, int bw, int bh, const uint32_t* palette, uint32_t outlineColor, bool flipX) {
    if (!bitmap || !palette || scale <= 0) {
        return;
    }

    auto sample = [&](int r, int c) -> uint8_t {
        if (r < 0 || r >= bh || c < 0 || c >= bw) {
            return 0;
        }
        const int srcCol = flipX ? (bw - 1 - c) : c;
        return bitmap[r * bw + srcCol];
    };

    for (int row = -1; row <= bh; ++row) {
        for (int col = -1; col <= bw; ++col) {
            const uint8_t colorIndex = sample(row, col);
            if (colorIndex != 0) {
                drawRect(x + col * scale, y + row * scale, scale, scale, palette[colorIndex]);
            } else if (
                sample(row - 1, col) != 0 ||
                sample(row + 1, col) != 0 ||
                sample(row, col - 1) != 0 ||
                sample(row, col + 1) != 0
            ) {
                drawRect(x + col * scale, y + row * scale, scale, scale, outlineColor);
            }
        }
    }
}

void Renderer::drawRgbaSprite(int x, int y, const uint32_t* pixels, int w, int h) {
    if (!pixels || w <= 0 || h <= 0) {
        return;
    }

    for (int row = 0; row < h; ++row) {
        for (int col = 0; col < w; ++col) {
            blendPixel(x + col, y + row, pixels[row * w + col]);
        }
    }
}

} // namespace GameEngine
