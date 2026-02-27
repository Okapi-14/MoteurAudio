cmake_minimum_required(VERSION 3.10)
project(MoteurAudio_G5)

# --- Standards C++ ---
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Chemins des dépendances ---
set(EXTERNAL_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external")
set(FMOD_DIR "${EXTERNAL_DIR}/fmod")
set(GLFW_DIR "${EXTERNAL_DIR}/glfw")
set(IMGUI_DIR "${EXTERNAL_DIR}/imgui")

# --- Sources du projet ---
set(PROJECT_SOURCES
    src/main.cpp
    src/Core.cpp
    src/Core.hpp
    src/AudioManager.cpp
    src/AudioManager.hpp
    src/InputManager.cpp
    src/InputManager.hpp
    # Backend ImGui (On utilise OpenGL3 + GLFW)
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/imgui_impl_opengl3.cpp
)

# --- Création de l'exécutable ---
add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

# --- Inclusions (Headers) ---
target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${FMOD_DIR}/include"
    "${GLFW_DIR}/include"
    "${IMGUI_DIR}"
)

# --- Liens (Bibliothèques) ---
if(MSVC)
    # Configuration spécifique pour Windows / Visual Studio
    target_link_libraries(${PROJECT_NAME} PRIVATE
        "${FMOD_DIR}/lib/fmod_vc.lib"
        "${GLFW_DIR}/lib/glfw3.lib"
        opengl32.lib
        user32.lib
        gdi32.lib
        shell32.lib
    )

    # Nettoyage des conflits de bibliothèques standards
    set_target_properties(${PROJECT_NAME} PROPERTIES
        LINK_FLAGS "/NODEFAULTLIB:LIBCMT"
    )

    # --- Automatisation : Copie des DLLs après la compilation ---
    # Pour que le .exe trouve fmod.dll et glfw3.dll tout seul
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${FMOD_DIR}/lib/fmod.dll" $<TARGET_FILE_DIR:${PROJECT_NAME}>
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${GLFW_DIR}/lib/glfw3.dll" $<TARGET_FILE_DIR:${PROJECT_NAME}>
    )
endif()