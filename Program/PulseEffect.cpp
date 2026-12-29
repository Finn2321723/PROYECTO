#include "PulseEffect.hpp"

#include <algorithm>
#include <cmath>

namespace GameEngine {

PulseEffect::PulseEffect(const Vector2& origin, float maxRadius, float duration)
    : Entity(origin), duration_(duration), maxRadius_(maxRadius) {}

void PulseEffect::update(float dt, const InputState& /*input*/) {
    elapsed_ += dt;
    if (elapsed_ >= duration_) {
        alive_ = false;
    }
}

void PulseEffect::render(Renderer& renderer) const {
    if (!alive_) {
        return;
    }

    const float t = std::min(1.0f, elapsed_ / duration_);
    // Curva de desaceleración suave para la onda
    const float eased = 1.0f - (1.0f - t) * (1.0f - t);
    const int radius = std::max(2, static_cast<int>(eased * maxRadius_));
    const uint8_t alpha = static_cast<uint8_t>((1.0f - t) * 255.0f);

    // Onda principal amarilla Undertale (#ecd469)
    const uint32_t gold = Renderer::rgba(0xEC, 0xD4, 0x69, alpha);
    renderer.drawCircleOutline(static_cast<int>(position_.x), static_cast<int>(position_.y), radius, 2, gold);

    // Onda secundaria interior blanca
    if (radius > 8) {
        const uint8_t innerAlpha = static_cast<uint8_t>((1.0f - t) * 180.0f);
        const uint32_t white = Renderer::rgba(0xFF, 0xFF, 0xFF, innerAlpha);
        renderer.drawCircleOutline(static_cast<int>(position_.x), static_cast<int>(position_.y), radius - 6, 1, white);
    }

    // 8 chispas geométricas en direcciones cardinales y diagonales
    constexpr float kDirs[8][2] = {
        { 1.0f,  0.0f}, {-1.0f,  0.0f}, { 0.0f,  1.0f}, { 0.0f, -1.0f},
        { 0.707f,  0.707f}, {-0.707f,  0.707f}, { 0.707f, -0.707f}, {-0.707f, -0.707f}
    };
    const float sparkDist = eased * (maxRadius_ + 6.0f);
    const uint32_t sparkColor = Renderer::rgba(0xEC, 0xD4, 0x69, alpha);
    for (int i = 0; i < 8; ++i) {
        const int sx = static_cast<int>(std::round(position_.x + kDirs[i][0] * sparkDist));
        const int sy = static_cast<int>(std::round(position_.y + kDirs[i][1] * sparkDist));
        renderer.drawRect(sx - 1, sy - 1, 2, 2, sparkColor);
    }
}

} // namespace GameEngine
