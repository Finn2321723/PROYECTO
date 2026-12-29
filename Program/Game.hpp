#pragma once

#include "Enlace.hpp"
#include "InputState.hpp"
#include "Renderer.hpp"
#include "Sprite.hpp"

#include <memory>
#include <vector>

namespace GameEngine {

/**
 * Orquestador principal del juego (Programación Orientada a Objetos).
 * Administra el renderizador, la entrada, el sprite jugable y los enlaces interactivos.
 */
class Game {
public:
    Game(int width = 320, int height = 240);

    void setKey(int keyCode, bool pressed);
    void update(float dt);
    void render();

    int tryInteract();
    int activeEnlaceIndex() const { return activeEnlaceIndex_; }
    const char* enlaceName(int index) const;
    const char* enlaceUrl(int index) const;

    const uint32_t* pixelBuffer() const { return renderer_.data(); }
    int width() const { return renderer_.width(); }
    int height() const { return renderer_.height(); }
    int interactionCount() const { return interactionCount_; }
    float playerX() const { return player_.position().x; }
    float playerY() const { return player_.position().y; }

private:
    static constexpr int kArenaMargin = 14;

    void updateActiveEnlace();

    Renderer renderer_;
    InputState input_;
    ArenaBounds arenaBounds_;
    Sprite player_;
    std::vector<std::unique_ptr<Enlace>> enlaces_;
    int activeEnlaceIndex_ = -1;
    int interactionCount_ = 0;
};

} // namespace GameEngine
