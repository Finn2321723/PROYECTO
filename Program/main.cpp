#include "Game.hpp"

#include <cstdint>
#include <memory>

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#define EXPORT_WASM EMSCRIPTEN_KEEPALIVE
#else
#define EXPORT_WASM
#endif

namespace {
std::unique_ptr<GameEngine::Game> g_game;
}

extern "C" {

EXPORT_WASM void game_init(int width, int height) {
    g_game = std::make_unique<GameEngine::Game>(width, height);
}

EXPORT_WASM void game_set_key(int keyCode, int pressed) {
    if (g_game) {
        g_game->setKey(keyCode, pressed != 0);
    }
}

EXPORT_WASM void game_update(float dt) {
    if (g_game) {
        g_game->update(dt);
    }
}

EXPORT_WASM void game_render() {
    if (g_game) {
        g_game->render();
    }
}

EXPORT_WASM int game_try_interact() {
    return g_game ? g_game->tryInteract() : -1;
}

EXPORT_WASM int game_get_active_enlace_index() {
    return g_game ? g_game->activeEnlaceIndex() : -1;
}

EXPORT_WASM const char* game_get_enlace_name(int index) {
    return g_game ? g_game->enlaceName(index) : "";
}

EXPORT_WASM const char* game_get_enlace_url(int index) {
    return g_game ? g_game->enlaceUrl(index) : "";
}

EXPORT_WASM const uint32_t* game_get_buffer() {
    return g_game ? g_game->pixelBuffer() : nullptr;
}

EXPORT_WASM int game_get_width() {
    return g_game ? g_game->width() : 0;
}

EXPORT_WASM int game_get_height() {
    return g_game ? g_game->height() : 0;
}

EXPORT_WASM int game_get_interaction_count() {
    return g_game ? g_game->interactionCount() : 0;
}

EXPORT_WASM int game_get_player_x() {
    return g_game ? static_cast<int>(g_game->playerX()) : 0;
}

EXPORT_WASM int game_get_player_y() {
    return g_game ? static_cast<int>(g_game->playerY()) : 0;
}

} // extern "C"

#ifndef __EMSCRIPTEN__
int main() {
    game_init(320, 240);
    game_set_key(static_cast<int>(GameEngine::KeyCode::D), 1);
    game_update(0.016f);
    game_render();
    return 0;
}
#endif
