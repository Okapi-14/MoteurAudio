#include "Core.hpp"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <GL/gl.h>

Core* Core::instance = nullptr;

bool Core::init(int width, int height, const char* title) {
    if (!glfwInit()) {
        return false;
    }
    instance = this;

    window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glfwSetKeyCallback(window, key_callback);
    if (!audio.init()) {
        std::cerr << "AudioManager init failed." << std::endl;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");
    imguiInitialized = true;

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

    return true;
}

void Core::key_callback(GLFWwindow* /*window*/, int key, int /*scancode*/, int action, int /*mods*/) {
    InputManager::handleKeyEvents(key, action);
}

void Core::run() {
    if (!window) {
        return;
    }

    float vol = 1.0f;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        if (ImGui::BeginMainMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                if (ImGui::MenuItem("Exit")) glfwSetWindowShouldClose(window, true);
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Window")) {
                ImGui::MenuItem("Audio Control", nullptr, true);
                ImGui::MenuItem("World Outliner", nullptr, true);
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }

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

        ImGui::Begin("World Outliner");
        if (ImGui::TreeNode("Scene")) {
            ImGui::BulletText("Main Camera");
            ImGui::BulletText("Directional Light");
            ImGui::TreePop();
        }
        ImGui::End();

        ImGui::Render();

        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.06f, 0.06f, 0.06f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        ImGuiIO& io = ImGui::GetIO();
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
    if (imguiInitialized) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        imguiInitialized = false;
    }

    audio.shutdown();

    if (window) {
        glfwDestroyWindow(window);
        window = nullptr;
    }

    glfwTerminate();
}
