cmake_minimum_required(VERSION 3.10)
project(MoteurG5_AudioInput)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(ALLOW_UNSUPPORTED_TOOLCHAIN "Allow building on non-MSVC toolchains (best-effort mode)" OFF)
option(ENABLE_FMOD "Enable FMOD audio backend" ON)
option(ENABLE_VULKAN_IMGUI_BACKEND "Build ImGui Vulkan backend sources and link Vulkan" OFF)

if(NOT MSVC AND NOT ALLOW_UNSUPPORTED_TOOLCHAIN)
    message(FATAL_ERROR "This project is configured with prebuilt Windows libraries only (FMOD/GLFW .lib/.dll). Build with Visual Studio on Windows, or configure with -DALLOW_UNSUPPORTED_TOOLCHAIN=ON for best-effort non-MSVC builds.")
endif()

if(NOT MSVC AND ALLOW_UNSUPPORTED_TOOLCHAIN)
    message(WARNING "Non-MSVC toolchain enabled in best-effort mode. Some optional backends may be unavailable depending on installed system libraries.")
endif()

set(FMOD_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/fmod")
set(GLFW_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/glfw")
set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/imgui")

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
    ${IMGUI_DIR}/imgui_impl_opengl3.cpp
)

if(ENABLE_VULKAN_IMGUI_BACKEND)
    list(APPEND PROJECT_SOURCES
        src/Renderer/VulkanRenderer.cpp
        src/Window/GLFWWindow.cpp
        ${IMGUI_DIR}/imgui_impl_vulkan.cpp
    )
endif()

add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${FMOD_DIR}/include"
    "${GLFW_DIR}/include"
    "${IMGUI_DIR}"
)

target_compile_definitions(${PROJECT_NAME} PRIVATE MOTEUR_ENABLE_FMOD=$<BOOL:${ENABLE_FMOD}>)

if(MSVC)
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
else()
    find_package(OpenGL QUIET)
    find_package(glfw3 QUIET)

    if(TARGET OpenGL::GL)
        target_link_libraries(${PROJECT_NAME} PRIVATE OpenGL::GL)
    else()
        message(WARNING "OpenGL development package not found. CMake generation continues, but build may fail unless OpenGL is available.")
    endif()
    if(TARGET glfw)
        target_link_libraries(${PROJECT_NAME} PRIVATE glfw)
    else()
        target_link_libraries(${PROJECT_NAME} PRIVATE glfw)
    endif()

    if(ENABLE_FMOD)
        find_library(FMOD_LIB fmod)
        if(FMOD_LIB)
            target_link_libraries(${PROJECT_NAME} PRIVATE ${FMOD_LIB})
        else()
            message(WARNING "ENABLE_FMOD is ON but no system FMOD library was found. Disable FMOD with -DENABLE_FMOD=OFF if link fails.")
        endif()
    endif()
endif()

if(ENABLE_VULKAN_IMGUI_BACKEND)
    find_package(Vulkan QUIET)
    if(TARGET Vulkan::Vulkan)
        target_link_libraries(${PROJECT_NAME} PRIVATE Vulkan::Vulkan)
    elseif(MSVC)
        target_link_libraries(${PROJECT_NAME} PRIVATE vulkan-1.lib)
    else()
        message(WARNING "Vulkan backend requested but Vulkan package was not found.")
    endif()

    target_compile_definitions(${PROJECT_NAME} PRIVATE IMGUI_IMPL_VULKAN_NO_PROTOTYPES=0)
endif()
