#pragma once

#include "Entity.hpp"

namespace GameEngine {

/**
 * Efecto visual de pulso generado al presionar la tecla E.
 * Dibuja ondas expansivas y chispas geométricas al estilo Undertale.
 */
class PulseEffect : public Entity {
public:
    PulseEffect(const Vector2& origin, float maxRadius = 46.0f, float duration = 0.45f);

    void update(float dt, const InputState& input) override;
    void render(Renderer& renderer) const override;

private:
    float elapsed_ = 0.0f;
    float duration_;
    float maxRadius_;
};

} // namespace GameEngine
