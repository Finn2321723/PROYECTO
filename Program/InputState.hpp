#pragma once

namespace GameEngine {

enum class KeyCode : int {
    W = 0,
    A = 1,
    S = 2,
    D = 3,
    E = 4,
    Count = 5
};

/**
 * Mantiene el estado actual y previo de las teclas de control (WASD y E)
 * para permitir tanto movimiento continuo como detección de flanco (justPressed).
 */
class InputState {
public:
    void setKey(KeyCode key, bool pressed) {
        const int idx = static_cast<int>(key);
        if (idx >= 0 && idx < static_cast<int>(KeyCode::Count)) {
            current_[idx] = pressed;
        }
    }

    void endFrame() {
        for (int i = 0; i < static_cast<int>(KeyCode::Count); ++i) {
            previous_[i] = current_[i];
        }
    }

    bool isDown(KeyCode key) const {
        const int idx = static_cast<int>(key);
        return (idx >= 0 && idx < static_cast<int>(KeyCode::Count)) ? current_[idx] : false;
    }

    bool justPressed(KeyCode key) const {
        const int idx = static_cast<int>(key);
        if (idx < 0 || idx >= static_cast<int>(KeyCode::Count)) {
            return false;
        }
        return current_[idx] && !previous_[idx];
    }

private:
    bool current_[static_cast<int>(KeyCode::Count)] = {false};
    bool previous_[static_cast<int>(KeyCode::Count)] = {false};
};

} // namespace GameEngine
