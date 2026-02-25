cmake_minimum_required(VERSION 3.20)
project(MoteurAudio LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (NOT WIN32)
    message(FATAL_ERROR "MoteurAudio currently targets Windows only because the bundled FMOD/GLFW binaries are .lib/.dll.")
endif()

find_package(Vulkan REQUIRED)

set(FMOD_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/fmod")
set(GLFW_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/glfw")
set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/imgui")

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/Core.cpp
    src/Core.hpp
    src/AudioManager.cpp
    src/AudioManager.hpp
    src/InputManager.cpp
    src/InputManager.hpp
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/imgui_impl_vulkan.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    "${FMOD_DIR}/include"
    "${GLFW_DIR}/include"
    "${IMGUI_DIR}"
)

add_library(glfw SHARED IMPORTED)
set_target_properties(glfw PROPERTIES
    IMPORTED_IMPLIB "${GLFW_DIR}/lib/glfw3.lib"
    IMPORTED_LOCATION "${GLFW_DIR}/lib/glfw3.dll"
)

add_library(fmod SHARED IMPORTED)
set_target_properties(fmod PROPERTIES
    IMPORTED_IMPLIB "${FMOD_DIR}/lib/fmod_vc.lib"
    IMPORTED_LOCATION "${FMOD_DIR}/lib/fmod.dll"
)

target_link_libraries(${PROJECT_NAME} PRIVATE Vulkan::Vulkan glfw fmod)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${FMOD_DIR}/lib/fmod.dll"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${GLFW_DIR}/lib/glfw3.dll"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
)
