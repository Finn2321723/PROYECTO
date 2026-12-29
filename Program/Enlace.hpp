#pragma once

#include "Entity.hpp"

#include <cstdint>
#include <string>

namespace GameEngine {

/**
 * Representa un elemento interactivo ("Enlace") ubicado en el mapa.
 * Cuando el jugador se posiciona encima y presiona E, abre su página destino.
 */
class Enlace : public Entity {
public:
    Enlace(
        const Vector2& centerPos,
        std::string name,
        std::string targetUrl,
        const uint32_t* pixels,
        int width,
        int height
    );

    void update(float dt, const InputState& input) override;
    void render(Renderer& renderer) const override;

    bool containsPlayer(const Vector2& playerTopLeft, float playerW, float playerH) const;
    void setHighlighted(bool highlighted) { highlighted_ = highlighted; }
    bool isHighlighted() const { return highlighted_; }

    const std::string& name() const { return name_; }
    const std::string& targetUrl() const { return targetUrl_; }

private:
    std::string name_;
    std::string targetUrl_;
    const uint32_t* pixels_;
    int width_;
    int height_;
    bool highlighted_ = false;
    float animTimer_ = 0.0f;
};

} // namespace GameEngine
