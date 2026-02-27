#include "InputManager.hpp"

std::map<int, bool> InputManager::keyStates;

void InputManager::handleKeyEvents(int key, int action) {
    if (action == 1) keyStates[key] = true;      // Press
    else if (action == 0) keyStates[key] = false; // Release
}

bool InputManager::isKeyPressed(int key) {
    return keyStates[key];
}