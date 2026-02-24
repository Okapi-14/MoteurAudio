cmake_minimum_required(VERSION 3.10)
project(MoteurG5_AudioInput)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# OPTIONS
option(ENABLE_FMOD "Enable FMOD audio backend" ON)
# On force l'activation de Vulkan ici ou via la ligne de commande
option(ENABLE_VULKAN_IMGUI_BACKEND "Build ImGui Vulkan backend" ON) 

# Chemins Externes
set(FMOD_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/fmod")
set(GLFW_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/glfw")
set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/imgui")

# --- CONFIGURATION VULKAN ---
if(ENABLE_VULKAN_IMGUI_BACKEND)
    # On aide CMake à trouver ton SDK spécifique
    set(Vulkan_SDK_PATH "C:/VulkanSDK/1.4.341.1")
    list(APPEND CMAKE_PREFIX_PATH "${Vulkan_SDK_PATH}")
    
    find_package(Vulkan REQUIRED)
    message(STATUS "Vulkan Found: ${Vulkan_LIBRARIES}")
endif()

# LISTE DES SOURCES
set(PROJECT_SOURCES
    src/main.cpp
    src/AudioManager.cpp
    src/AudioManager.hpp
    src/InputManager.cpp
    src/InputManager.hpp
    src/Core.cpp
    src/Core.hpp
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_impl_glfw.cpp
)

# Gestion des Backends ImGui
if(ENABLE_VULKAN_IMGUI_BACKEND)
    list(APPEND PROJECT_SOURCES 
        src/Renderer/RendererVulkan.cpp 
        # src/Window/GLFWWindow.cpp # Décommente si le fichier existe
        ${IMGUI_DIR}/imgui_impl_vulkan.cpp
    )
    add_definitions(-DIMGUI_IMPL_VULKAN_HAS_DYNAMIC_RENDERING)
else()
    list(APPEND PROJECT_SOURCES ${IMGUI_DIR}/imgui_impl_opengl3.cpp)
endif()

add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

# INCLUDES
target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${FMOD_DIR}/include"
    "${GLFW_DIR}/include"
    "${IMGUI_DIR}"
    ${Vulkan_INCLUDE_DIRS}
)

# LIBRARIES (Windows / MSVC)
if(MSVC)
    target_link_libraries(${PROJECT_NAME} PRIVATE
        "${FMOD_DIR}/lib/fmod_vc.lib"
        "${GLFW_DIR}/lib/glfw3.lib"
        ${Vulkan_LIBRARIES}
        opengl32.lib
        user32.lib
        gdi32.lib
        shell32.lib
    )

    # Nettoyage des conflits de librairies standard
    set_target_properties(${PROJECT_NAME} PROPERTIES
        LINK_FLAGS "/NODEFAULTLIB:LIBCMT /NODEFAULTLIB:MSVCRT"
    )

    # Copie des DLLs après build
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${FMOD_DIR}/lib/fmod.dll" $<TARGET_FILE_DIR:${PROJECT_NAME}>
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${GLFW_DIR}/lib/glfw3.dll" $<TARGET_FILE_DIR:${PROJECT_NAME}>
    )
endif()