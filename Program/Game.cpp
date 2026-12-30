#include "Game.hpp"
#include "EnlaceSprites.hpp"

#include <algorithm>

namespace GameEngine {

Game::Game(int width, int height)
    : renderer_(width, height),
      arenaBounds_{
          static_cast<float>(kArenaMargin),
          static_cast<float>(kArenaMargin),
          static_cast<float>(width - kArenaMargin),
          static_cast<float>(height - kArenaMargin)
      },
      player_(Vector2(static_cast<float>(width) * 0.5f - 12.0f, static_cast<float>(height) * 0.5f - 14.0f), arenaBounds_) {
    enlaces_.push_back(std::make_unique<Enlace>(
        Vector2(51.0f, 95.0f),
        "Perseverancia",
        "programas_regalados_enlace.html",
        kPerseveranciaSprite.data(),
        kEnlaceSpriteWidth,
        kEnlaceSpriteHeight
    ));
    enlaces_.push_back(std::make_unique<Enlace>(
        Vector2(163.0f, 30.0f),
        "Amabilidad",
        "fotos_juntos_enlace.html",
        kAmabilidadSprite.data(),
        kEnlaceSpriteWidth,
        kEnlaceSpriteHeight
    ));
    enlaces_.push_back(std::make_unique<Enlace>(
        Vector2(278.0f, 112.0f),
        "Integridad",
        "regalos_obtenidos_enlace.html",
        kIntegridadSprite.data(),
        kEnlaceSpriteWidth,
        kEnlaceSpriteHeight
    ));
    enlaces_.push_back(std::make_unique<Enlace>(
        Vector2(162.0f, 210.0f),
        "Determinacion",
        "365_dias_mas_juntos.html",
        kDeterminacionSprite.data(),
        kEnlaceSpriteWidth,
        kEnlaceSpriteHeight
    ));
}

void Game::setKey(int keyCode, bool pressed) {
    if (keyCode >= 0 && keyCode < static_cast<int>(KeyCode::Count)) {
        input_.setKey(static_cast<KeyCode>(keyCode), pressed);
    }
}

void Game::updateActiveEnlace() {
    activeEnlaceIndex_ = -1;
    const Vector2 playerPos = player_.position();
    const float playerW = player_.width();
    const float playerH = player_.height();

    for (size_t i = 0; i < enlaces_.size(); ++i) {
        const bool overlapping = enlaces_[i]->containsPlayer(playerPos, playerW, playerH);
        enlaces_[i]->setHighlighted(overlapping);
        if (overlapping && activeEnlaceIndex_ == -1) {
            activeEnlaceIndex_ = static_cast<int>(i);
        }
    }
}

void Game::update(float dt) {
    const float clampedDt = std::min(dt, 0.05f);

    player_.update(clampedDt, input_);

    for (auto& enlace : enlaces_) {
        enlace->update(clampedDt, input_);
    }
    updateActiveEnlace();

    input_.endFrame();
}

int Game::tryInteract() {
    updateActiveEnlace();
    if (activeEnlaceIndex_ >= 0) {
        ++interactionCount_;
    }
    return activeEnlaceIndex_;
}

const char* Game::enlaceName(int index) const {
    if (index < 0 || index >= static_cast<int>(enlaces_.size())) {
        return "";
    }
    return enlaces_[static_cast<size_t>(index)]->name().c_str();
}

const char* Game::enlaceUrl(int index) const {
    if (index < 0 || index >= static_cast<int>(enlaces_.size())) {
        return "";
    }
    return enlaces_[static_cast<size_t>(index)]->targetUrl().c_str();
}

void Game::render() {
    // Fondo transparente para mostrar Program/Sprites/background.png debajo del lienzo
    renderer_.clear(Renderer::rgba(0x00, 0x00, 0x00, 0x00));

    // Enlaces interactivos en el suelo del mapa
    for (const auto& enlace : enlaces_) {
        enlace->render(renderer_);
    }

    // Sprite jugable encima de los enlaces
    player_.render(renderer_);
}

} // namespace GameEngine
