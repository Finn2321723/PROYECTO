#pragma once

#include "Entity.hpp"

namespace GameEngine {

struct ArenaBounds {
    float left = 0.0f;
    float top = 0.0f;
    float right = 320.0f;
    float bottom = 240.0f;
};

/**
 * Representa al personaje jugable controlado con las teclas WASD.
 */
class Sprite : public Entity {
public:
    Sprite(const Vector2& startPos, const ArenaBounds& bounds);

    void update(float dt, const InputState& input) override;
    void render(Renderer& renderer) const override;

    Vector2 center() const;
    float width() const;
    float height() const;
    bool isMoving() const { return moving_; }

private:
    ArenaBounds bounds_;
    float speed_ = 110.0f;
    int pixelScale_ = 2;
    bool facingLeft_ = false;
    bool moving_ = false;
    float walkTimer_ = 0.0f;
};

} // namespace GameEngine
