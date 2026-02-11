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
    if (!window) return false;

    glfwSetKeyCallback(window, key_callback);
    audio.init();

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);

    // On passe NULL ici pour dire à ImGui d'utiliser le loader par défaut de Windows
    // Si ça plante encore, essaie "#version 130"
    if (!ImGui_ImplOpenGL3_Init(NULL)) {
        std::cerr << "Erreur ImGui OpenGL Init" << std::endl;
        return false;

        return true;
    }
}

void Core::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    InputManager::handleKeyEvents(key, action);
}

void Core::run() {
    bool soundPlayed = false;
    // INITIALISATION IMGUI
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        // --- SECTION TEST (A remplacer par la logique de jeu plus tard) ---
        if (InputManager::isKeyPressed(GLFW_KEY_SPACE)) {
            if (!soundPlayed) {
                audio.play2DSound("assets/sounds/test.wav");
                soundPlayed = true;
                std::cout << "Lecture du son via Engine!" << std::endl;
            }
        }
        else {
            soundPlayed = false;
        }
        // -----------------------------------------------------------------
        // NOUVELLE FRAME
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // TA FENÊTRE DE TEST
        ImGui::Begin("Audio Control Panel");
        if (ImGui::Button("Play Test Sound")) {
            audio.play2DSound("assets/sounds/test.wav");
        }
        ImGui::End();

        // RENDU
        ImGui::Render();
        // NOTE: Si tu n'as pas de moteur de rendu, ImGui a besoin de vider l'écran
        // Tu peux ajouter #include <GL/gl.h> et utiliser glClear(0x00004000);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        audio.update();
        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void Core::cleanup() {
    glfwDestroyWindow(window);
    glfwTerminate();
}