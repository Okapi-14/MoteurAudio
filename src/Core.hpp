#pragma once

#include "AudioManager.hpp"
#include "InputManager.hpp"
#include "Renderer/RendererVulkan.hpp"

struct GLFWwindow;

class Core {
public:
    bool initialize();
    void run();
    void cleanup();

private:
    void drawMainMenuBar();
    void drawViewportWindow();
    void drawAssetBrowserWindow();
    void drawAudioMixerWindow();

    GLFWwindow* window_ = nullptr;
    RendererVulkan renderer_;
    AudioManager audio_;
    InputManager input_;

    float masterVolume_ = 1.0f;
    bool showViewport_ = true;
    bool showAssetBrowser_ = true;
    bool showAudioMixer_ = true;
};
