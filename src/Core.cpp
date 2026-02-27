#include "Core.hpp"
#include "InputManager.hpp"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>

bool Core::init(int width, int height, const char* title) {
    if (!glfwInit()) return false;

    m_window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!m_window) return false;

    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1); 

    glfwSetKeyCallback(m_window, [](GLFWwindow*, int key, int, int action, int) {
        InputManager::handleKeyEvents(key, action);
        });

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable; // Mode Unreal (fenêtres détachables)

    ImGui_ImplGlfw_InitForOpenGL(m_window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    return m_audio.init();
}

void Core::renderUI() {
    
    ImGui::DockSpaceOverViewport(ImGui::GetMainViewport()->ID);

    // Barre de menu
    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Exit")) glfwSetWindowShouldClose(m_window, true);
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }

    // Fenêtre Audio
    ImGui::Begin("Audio Mixer");
    ImGui::Text("Paramètres globaux");
    if (ImGui::SliderFloat("Master Volume", &m_volume, 0.0f, 1.0f)) {
        m_audio.setMasterVolume(m_volume);
    }
    if (ImGui::Button("Play test.wav", ImVec2(150, 40))) {
        m_audio.play2DSound("C:/Users/Antoine/Documents/GitHub/MoteurAudio/assets/sounds/test.mp3");
    }
    ImGui::End();

    // Fenêtre Placeholders (Style Unreal)
    ImGui::Begin("Content Browser");
    ImGui::Text("Dossier: assets/sounds/");
    ImGui::Selectable("test.wav", true);
    ImGui::End();

    ImGui::Begin("Viewport");
    ImGui::Text("Rendu 3D (OpenGL)");
    ImGui::End();
}

void Core::run() {
    while (!glfwWindowShouldClose(m_window)) {
        glfwPollEvents();
        m_audio.update();

        if (InputManager::isKeyPressed(GLFW_KEY_ESCAPE)) break;

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        renderUI();

        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(m_window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(m_window);
    }
}

void Core::cleanup() {
    m_audio.shutdown();
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(m_window);
    glfwTerminate();
}