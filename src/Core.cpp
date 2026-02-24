#include "Core.hpp"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <GLFW/glfw3.h>

#include <filesystem>
#include <iostream>
#include <string>

bool Core::initialize() {
    if (!glfwInit()) {
        std::cerr << "[Core] Failed to initialize GLFW.\n";
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window_ = glfwCreateWindow(1280, 720, "Moteur Audio - Editor", nullptr, nullptr);
    if (window_ == nullptr) {
        std::cerr << "[Core] Failed to create GLFW window.\n";
        cleanup();
        return false;
    }

    glfwMakeContextCurrent(window_);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGui::StyleColorsDark();

    if (!ImGui_ImplGlfw_InitForOpenGL(window_, true)) {
        std::cerr << "[Core] Failed to initialize ImGui GLFW backend.\n";
        cleanup();
        return false;
    }

    if (!ImGui_ImplOpenGL3_Init("#version 330")) {
        std::cerr << "[Core] Failed to initialize ImGui OpenGL3 backend.\n";
        cleanup();
        return false;
    }

    if (!renderer_.initialize(window_)) {
        std::cerr << "[Core] Renderer initialization failed.\n";
        cleanup();
        return false;
    }

    if (!audio_.initialize()) {
        std::cerr << "[Core] Audio initialization failed.\n";
        cleanup();
        return false;
    }

    return true;
}

void Core::run() {
    while (!glfwWindowShouldClose(window_)) {
        glfwPollEvents();
        input_.update(window_);

        if (input_.isKeyPressed(GLFW_KEY_ESCAPE)) {
            glfwSetWindowShouldClose(window_, GLFW_TRUE);
        }

        audio_.update();

        renderer_.beginFrame();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport());

        drawMainMenuBar();
        drawViewportWindow();
        drawAssetBrowserWindow();
        drawAudioMixerWindow();

        ImGui::Render();

        int displayWidth = 0;
        int displayHeight = 0;
        glfwGetFramebufferSize(window_, &displayWidth, &displayHeight);
        glViewport(0, 0, displayWidth, displayHeight);
        glClearColor(0.08f, 0.08f, 0.08f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window_);
        renderer_.endFrame();
    }
}

void Core::cleanup() {
    renderer_.cleanup();
    audio_.cleanup();

    if (ImGui::GetCurrentContext() != nullptr) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
    }

    if (window_ != nullptr) {
        glfwDestroyWindow(window_);
        window_ = nullptr;
    }

    glfwTerminate();
}

void Core::drawMainMenuBar() {
    if (!ImGui::BeginMainMenuBar()) {
        return;
    }

    if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem("Quit")) {
            glfwSetWindowShouldClose(window_, GLFW_TRUE);
        }
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Windows")) {
        ImGui::MenuItem("Viewport", nullptr, &showViewport_);
        ImGui::MenuItem("Asset Browser", nullptr, &showAssetBrowser_);
        ImGui::MenuItem("Audio Mixer", nullptr, &showAudioMixer_);
        ImGui::EndMenu();
    }

    ImGui::EndMainMenuBar();
}

void Core::drawViewportWindow() {
    if (!showViewport_) {
        return;
    }

    ImGui::Begin("Viewport", &showViewport_);
    const ImVec2 min = ImGui::GetCursorScreenPos();
    const ImVec2 avail = ImGui::GetContentRegionAvail();
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    drawList->AddRectFilled(min, ImVec2(min.x + avail.x, min.y + avail.y), IM_COL32(45, 45, 45, 255));
    ImGui::Dummy(avail);
    ImGui::End();
}

void Core::drawAssetBrowserWindow() {
    if (!showAssetBrowser_) {
        return;
    }

    ImGui::Begin("Asset Browser", &showAssetBrowser_);

    const std::filesystem::path soundFolder{"assets/sounds"};
    if (std::filesystem::exists(soundFolder) && std::filesystem::is_directory(soundFolder)) {
        for (const auto& entry : std::filesystem::directory_iterator(soundFolder)) {
            if (entry.is_regular_file()) {
                ImGui::BulletText("%s", entry.path().filename().string().c_str());
            }
        }
    } else {
        ImGui::TextUnformatted("Folder not found: assets/sounds/");
    }

    ImGui::End();
}

void Core::drawAudioMixerWindow() {
    if (!showAudioMixer_) {
        return;
    }

    ImGui::Begin("Audio Mixer", &showAudioMixer_);

    if (ImGui::SliderFloat("Master Volume", &masterVolume_, 0.0f, 1.0f, "%.2f")) {
        audio_.setMasterVolume(masterVolume_);
    }

    if (ImGui::Button("Play")) {
        // TODO: Replace this path with your own .wav test file.
        // Example: "C:/MyProject/assets/sounds/my_preview.wav"
        constexpr const char* testSoundPath = "assets/sounds/test.wav";
        audio_.playTestSound(testSoundPath);
    }

    ImGui::End();
}
