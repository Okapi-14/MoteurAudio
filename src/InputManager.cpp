#include "InputManager.hpp"

// On inclura GLFW ici plus tard pour avoir accès aux constantes
// #include <GLFW/glfw3.h>

std::map<int, bool> InputManager::keyStates;

void InputManager::handleKeyEvents(int key, int action) {
    // 1 = Pressé, 0 = Relâché (selon les defines de GLFW)
    if (action == 1) {
        keyStates[key] = true;
    }
    else if (action == 0) {
        keyStates[key] = false;
    }
}

bool InputManager::isKeyPressed(int key) {
    auto it = keyStates.find(key);
    if (it != keyStates.end()) {
        return it->second;
    }
    return false;
}