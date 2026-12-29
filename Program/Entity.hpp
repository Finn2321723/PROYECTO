#pragma once

#include "InputState.hpp"
#include "Renderer.hpp"
#include "Vector2.hpp"

namespace GameEngine {

/**
 * Clase base abstracta para todas las entidades del juego.
 */
class Entity {
public:
    explicit Entity(const Vector2& pos) : position_(pos) {}
    virtual ~Entity() = default;

    virtual void update(float dt, const InputState& input) = 0;
    virtual void render(Renderer& renderer) const = 0;

    const Vector2& position() const { return position_; }
    bool isAlive() const { return alive_; }

protected:
    Vector2 position_;
    bool alive_ = true;
};

} // namespace GameEngine
