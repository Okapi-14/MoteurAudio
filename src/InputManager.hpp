#pragma once
#include <map>

// On n'inclut pas GLFW ici pour éviter de polluer tout le projet
// On utilisera juste les ID de touches (int)
class InputManager {
public:
    static void handleKeyEvents(int key, int action);
    static bool isKeyPressed(int key);

private:
    static std::map<int, bool> keyStates;
};