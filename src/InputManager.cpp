#include "InputManager.hpp"
#include <GLFW/glfw3.h>

std::map<int, bool> InputManager::keyStates;

void InputManager::handleKeyEvents(int key, int action) {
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
