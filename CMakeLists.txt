cmake_minimum_required(VERSION 3.10)
project(MoteurG5_AudioInput)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(ENABLE_FMOD "Enable FMOD audio backend" ON)
option(ENABLE_VULKAN_IMGUI_BACKEND "Build ImGui Vulkan backend" OFF)

set(FMOD_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/fmod")
set(GLFW_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/glfw")
set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/imgui")

if(ENABLE_VULKAN_IMGUI_BACKEND)
    set(Vulkan_SDK_PATH "C:/VulkanSDK/1.4.341.1")
    list(APPEND CMAKE_PREFIX_PATH "${Vulkan_SDK_PATH}")
    find_package(Vulkan REQUIRED)
    message(STATUS "Vulkan Found: ${Vulkan_LIBRARIES}")
endif()

set(PROJECT_SOURCES
    src/main.cpp
    src/Core.cpp
    src/Core.hpp
    src/AudioManager.cpp
    src/AudioManager.hpp
    src/InputManager.cpp
    src/InputManager.hpp
    src/Renderer/RendererVulkan.cpp
    src/Renderer/RendererVulkan.hpp
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/imgui_impl_opengl3.cpp
)

if(ENABLE_VULKAN_IMGUI_BACKEND)
    list(APPEND PROJECT_SOURCES ${IMGUI_DIR}/imgui_impl_vulkan.cpp)
    add_definitions(-DIMGUI_IMPL_VULKAN_HAS_DYNAMIC_RENDERING)
endif()

add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${FMOD_DIR}/include"
    "${GLFW_DIR}/include"
    "${IMGUI_DIR}"
    ${Vulkan_INCLUDE_DIRS}
)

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

    set_target_properties(${PROJECT_NAME} PROPERTIES
        LINK_FLAGS "/NODEFAULTLIB:LIBCMT /NODEFAULTLIB:MSVCRT"
    )

    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${FMOD_DIR}/lib/fmod.dll" $<TARGET_FILE_DIR:${PROJECT_NAME}>
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${GLFW_DIR}/lib/glfw3.dll" $<TARGET_FILE_DIR:${PROJECT_NAME}>
    )
endif()
