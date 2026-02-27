#pragma once
#include <map>

class InputManager {
public:
    static void handleKeyEvents(int key, int action);
    static bool isKeyPressed(int key);

private:
    static std::map<int, bool> keyStates;
};