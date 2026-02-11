cmake_minimum_required(VERSION 3.10)
project(MoteurG5_AudioInput)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. ON DÉFINIT LES CHEMINS D'ABORD
set(FMOD_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/fmod")
set(GLFW_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/glfw")
set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/imgui") 

# 2. LISTE DES SOURCES
add_executable(${PROJECT_NAME} 
    src/main.cpp 
    src/AudioManager.cpp 
    src/AudioManager.hpp
    src/InputManager.cpp
    src/InputManager.hpp
    src/Core.cpp
    src/Core.hpp
    # ImGui de base
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    # ImGui Backends
    ${IMGUI_DIR}/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/imgui_impl_opengl3.cpp
    #${IMGUI_DIR}/imgui_impl_vulkan.cpp
)

# 3. DOSSIERS D'INCLUSION
target_include_directories(${PROJECT_NAME} PRIVATE 
    "${FMOD_DIR}/include"
    "${GLFW_DIR}/include"
    "${IMGUI_DIR}"
)

# 4. LIENS (Inchangé)
target_link_libraries(${PROJECT_NAME} PRIVATE 
    "${FMOD_DIR}/lib/fmod_vc.lib"
    "${GLFW_DIR}/lib/glfw3.lib"
    opengl32.lib
    user32.lib
    gdi32.lib
    shell32.lib
    vcruntime.lib
    msvcrt.lib
    msvcrtd.lib
    vcruntimed.lib
    ucrtd.lib
    legacy_stdio_definitions.lib
)

# 5. PROPRIÉTÉS ET COPIE DLL
set_target_properties(${PROJECT_NAME} PROPERTIES 
    LINK_FLAGS "/NODEFAULTLIB:LIBCMT /NODEFAULTLIB:MSVCRT"
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${FMOD_DIR}/lib/fmod.dll" $<TARGET_FILE_DIR:${PROJECT_NAME}>
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${GLFW_DIR}/lib/glfw3.dll" $<TARGET_FILE_DIR:${PROJECT_NAME}> 
)