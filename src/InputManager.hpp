#pragma once

#include <GLFW/glfw3.h>
#include <unordered_map>

class InputManager {
public:
    void update(GLFWwindow* window);
    bool isKeyPressed(int key) const;

private:
    std::unordered_map<int, bool> previousKeyStates_;
    std::unordered_map<int, bool> currentKeyStates_;
};
