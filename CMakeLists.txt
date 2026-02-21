cmake_minimum_required(VERSION 3.10)
project(MoteurG5_AudioInput)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT MSVC)
    message(FATAL_ERROR "This project is configured with prebuilt Windows libraries only (FMOD/GLFW .lib/.dll). Build with Visual Studio on Windows.")
endif()

set(FMOD_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/fmod")
set(GLFW_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/glfw")
set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/imgui")

add_executable(${PROJECT_NAME}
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
    ${IMGUI_DIR}/imgui_impl_opengl3.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    "${FMOD_DIR}/include"
    "${GLFW_DIR}/include"
    "${IMGUI_DIR}"
)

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

set_target_properties(${PROJECT_NAME} PROPERTIES
    LINK_FLAGS "/NODEFAULTLIB:LIBCMT /NODEFAULTLIB:MSVCRT"
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${FMOD_DIR}/lib/fmod.dll" $<TARGET_FILE_DIR:${PROJECT_NAME}>
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${GLFW_DIR}/lib/glfw3.dll" $<TARGET_FILE_DIR:${PROJECT_NAME}>
)
