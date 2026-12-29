#include "Sprite.hpp"

#include <algorithm>
#include <cmath>

namespace GameEngine
{

    namespace
    {
        // Sprite geométrico/pixel-art estilo Undertale (12x14 píxeles)
        // 0 = transparente, 1 = blanco (#FFFFFF), 2 = gris sombra (#A9B1C6), 3 = amarillo Undertale (#ECD469), 4 = núcleo rojo/alma (#FF3B4E)
        constexpr int kSpriteWidth = 12;
        constexpr int kSpriteHeight = 14;
        constexpr uint8_t kSpriteIdle[kSpriteWidth * kSpriteHeight] = {
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0,
            0, 0, 1, 1, 2, 2, 2, 2, 1, 1, 0, 0,
            0, 1, 1, 2, 2, 2, 2, 2, 2, 1, 1, 0,
            0, 1, 1, 2, 0, 2, 2, 0, 2, 1, 1, 0,
            0, 0, 1, 2, 0, 2, 2, 0, 2, 1, 0, 0,
            0, 0, 1, 1, 2, 2, 2, 2, 1, 1, 0, 0,
            0, 0, 0, 3, 3, 3, 3, 3, 3, 0, 0, 0,
            0, 0, 1, 1, 3, 4, 4, 3, 1, 1, 0, 0,
            0, 0, 1, 1, 1, 4, 4, 1, 1, 1, 0, 0,
            0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
            0, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 0,
            0, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

        constexpr uint8_t kSpriteWalk1[kSpriteWidth * kSpriteHeight] = {
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0,
            0, 0, 1, 1, 2, 2, 2, 2, 1, 1, 0, 0,
            0, 1, 1, 2, 2, 2, 2, 2, 2, 1, 1, 0,
            0, 1, 1, 2, 0, 2, 2, 0, 2, 1, 1, 0,
            0, 0, 1, 2, 0, 2, 2, 0, 2, 1, 0, 0,
            0, 0, 1, 1, 2, 2, 2, 2, 1, 1, 0, 0,
            0, 0, 0, 3, 3, 3, 3, 3, 3, 0, 0, 0,
            0, 0, 1, 1, 3, 4, 4, 3, 1, 1, 0, 0,
            0, 0, 1, 1, 1, 4, 4, 1, 1, 1, 0, 0,
            0, 0, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0,
            0, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

        constexpr uint8_t kSpriteWalk2[kSpriteWidth * kSpriteHeight] = {
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0,
            0, 0, 1, 1, 2, 2, 2, 2, 1, 1, 0, 0,
            0, 1, 1, 2, 2, 2, 2, 2, 2, 1, 1, 0,
            0, 1, 1, 2, 0, 2, 2, 0, 2, 1, 1, 0,
            0, 0, 1, 2, 0, 2, 2, 0, 2, 1, 0, 0,
            0, 0, 1, 1, 2, 2, 2, 2, 1, 1, 0, 0,
            0, 0, 0, 3, 3, 3, 3, 3, 3, 0, 0, 0,
            0, 0, 1, 1, 3, 4, 4, 3, 1, 1, 0, 0,
            0, 0, 1, 1, 1, 4, 4, 1, 1, 1, 0, 0,
            0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 0, 0,
            0, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 0,
            0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    } // namespace

    Sprite::Sprite(const Vector2 &startPos, const ArenaBounds &bounds)
        : Entity(startPos), bounds_(bounds) {}

    void Sprite::update(float dt, const InputState &input)
    {
        Vector2 dir(0.0f, 0.0f);
        if (input.isDown(KeyCode::W))
            dir.y -= 1.0f;
        if (input.isDown(KeyCode::S))
            dir.y += 1.0f;
        if (input.isDown(KeyCode::A))
            dir.x -= 1.0f;
        if (input.isDown(KeyCode::D))
            dir.x += 1.0f;

        moving_ = (dir.x != 0.0f || dir.y != 0.0f);
        if (moving_)
        {
            if (dir.x < 0.0f)
                facingLeft_ = true;
            if (dir.x > 0.0f)
                facingLeft_ = false;

            position_ += dir.normalized() * (speed_ * dt);
            walkTimer_ += dt;
        }
        else
        {
            walkTimer_ = 0.0f;
        }

        const float spriteW = width();
        const float spriteH = height();
        position_.x = std::clamp(position_.x, bounds_.left, bounds_.right - spriteW);
        position_.y = std::clamp(position_.y, bounds_.top, bounds_.bottom - spriteH);
    }

    void Sprite::render(Renderer &renderer) const
    {
        const int walkStep = static_cast<int>(walkTimer_ * 8.0f) % 2;
        const uint8_t *frame = kSpriteIdle;
        if (moving_)
        {
            frame = (walkStep == 0) ? kSpriteWalk1 : kSpriteWalk2;
        }
        const uint32_t palette[5] = {
            0,
            Renderer::rgba(0xFF, 0xFC, 0xFC),
            Renderer::rgba(0xFF, 0xE3, 0xBC),
            Renderer::rgba(0xEC, 0xD4, 0x69),
            Renderer::rgba(0xD8, 0x00, 0xFF)};

        const int bobOffset = (moving_ && walkStep == 1) ? -1 : 0;
        renderer.drawBitmapWithOutline(
            static_cast<int>(std::round(position_.x)),
            static_cast<int>(std::round(position_.y)) + bobOffset,
            pixelScale_,
            frame,
            kSpriteWidth,
            kSpriteHeight,
            palette,
            Renderer::rgba(0x00, 0x00, 0x00),
            facingLeft_);
    }

    Vector2 Sprite::center() const
    {
        return Vector2(
            position_.x + width() * 0.5f,
            position_.y + height() * 0.5f);
    }

    float Sprite::width() const
    {
        return static_cast<float>(kSpriteWidth * pixelScale_);
    }

    float Sprite::height() const
    {
        return static_cast<float>(kSpriteHeight * pixelScale_);
    }

} // namespace GameEngine
