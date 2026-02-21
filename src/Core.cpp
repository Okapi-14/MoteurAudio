#include "Core.hpp"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <GL/gl.h>

Core* Core::instance = nullptr;

bool Core::init(int width, int height, const char* title) {
    if (!glfwInit()) return false;
    instance = this;

    window = glfwCreateWindow(width, height, title, NULL, NULL);
    if (!window) {
        glfwTerminate();
        return false;
    }

    // --- ÉTAPE CRUCIALE POUR OPENGL ---
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Active la V-Sync pour éviter que le CPU ne chauffe à 100%
    // ----------------------------------

    glfwSetKeyCallback(window, key_callback);
    audio.init();

    // Initialisation ImGui (UNE SEULE FOIS ICI)
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    return true; // Ne pas oublier de retourner true à la fin !
}

void Core::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    InputManager::handleKeyEvents(key, action);
}

void Core::run() {
    // 1. Activer le Docking dans les options (à faire une seule fois, ici ou dans init)
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable; // Optionnel : permet de sortir les fenêtres de l'appli

    float vol = 1.0f;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        // --- NOUVELLE FRAME ---
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // 2. Création du DockSpace qui couvre toute la fenêtre GLFW
            audio.play2DSound("assets/sounds/test.mp3");
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    if (window) {
        glfwDestroyWindow(window);
        window = nullptr;
    }

        // 3. Barre de Menu (Style Unreal)
        if (ImGui::BeginMainMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                if (ImGui::MenuItem("Exit")) glfwSetWindowShouldClose(window, true);
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Window")) {
                ImGui::MenuItem("Audio Control", NULL, true);
                ImGui::MenuItem("World Outliner", NULL, true);
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }

        // 4. Fenêtre "Details" (Ancrable)
        ImGui::Begin("Details");
        ImGui::Text("Audio Settings");
        ImGui::Separator();
        if (ImGui::SliderFloat("Master Volume", &vol, 0.0f, 1.0f)) {
            audio.setMasterVolume(vol);
        }
        if (ImGui::Button("Play Test Sound", ImVec2(ImGui::GetContentRegionAvail().x, 30))) {
            audio.play2DSound("assets/sounds/test.wav");
        }
        ImGui::End();

        // 5. Fenêtre "World Outliner" (Ancrable)
        ImGui::Begin("World Outliner");
        if (ImGui::TreeNode("Scene")) {
            ImGui::BulletText("Main Camera");
            ImGui::BulletText("Directional Light");
            ImGui::TreePop();
        }
        ImGui::End();

        // --- RENDU ---
        ImGui::Render();

        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.06f, 0.06f, 0.06f, 1.0f); // Très sombre comme Unreal
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        // Nécessaire si ViewportsEnable est actif (permet de bouger les fenêtres hors de la zone principale)
        if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
            GLFWwindow* backup_current_context = glfwGetCurrentContext();
            ImGui::UpdatePlatformWindows();
            ImGui::RenderPlatformWindowsDefault();
            glfwMakeContextCurrent(backup_current_context);
        }

        audio.update();
        glfwSwapBuffers(window);
    }
}

void Core::cleanup() {
    glfwDestroyWindow(window);
    glfwTerminate();
}