#include "Enlace.hpp"

#include <cmath>

namespace GameEngine {

Enlace::Enlace(
    const Vector2& centerPos,
    std::string name,
    std::string targetUrl,
    const uint32_t* pixels,
    int width,
    int height
)
    : Entity(centerPos),
      name_(std::move(name)),
      targetUrl_(std::move(targetUrl)),
      pixels_(pixels),
      width_(width),
      height_(height) {}

void Enlace::update(float dt, const InputState& /*input*/) {
    animTimer_ += dt;
}

void Enlace::render(Renderer& renderer) const {
    const int bobOffset = highlighted_ ? static_cast<int>(std::round(std::sin(animTimer_ * 6.0f))) : 0;
    const int drawX = static_cast<int>(std::round(position_.x)) - width_ / 2;
    const int drawY = static_cast<int>(std::round(position_.y)) - height_ / 2 + bobOffset;
    renderer.drawRgbaSprite(drawX, drawY, pixels_, width_, height_);
}

bool Enlace::containsPlayer(const Vector2& playerTopLeft, float playerW, float playerH) const {
    const float left = position_.x - static_cast<float>(width_) * 0.5f;
    const float top = position_.y - static_cast<float>(height_) * 0.5f;
    const float right = left + static_cast<float>(width_);
    const float bottom = top + static_cast<float>(height_);

    const float pLeft = playerTopLeft.x;
    const float pTop = playerTopLeft.y;
    const float pRight = pLeft + playerW;
    const float pBottom = pTop + playerH;

    return (pLeft < right) && (pRight > left) && (pTop < bottom) && (pBottom > top);
}

} // namespace GameEngine
