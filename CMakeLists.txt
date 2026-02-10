cmake_minimum_required(VERSION 3.10)
project(MoteurG5_AudioInput)

set(CMAKE_CXX_STANDARD 20)

# Chemins relatifs
set(FMOD_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/fmod")
set(GLFW_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/glfw")

add_executable(${PROJECT_NAME} 
    src/main.cpp 
    src/AudioManager.cpp 
    src/AudioManager.hpp
    src/InputManager.cpp
    src/InputManager.hpp
)

# Includes
target_include_directories(${PROJECT_NAME} PRIVATE 
    "${FMOD_DIR}/include"
    "${GLFW_DIR}/include"
)

# Liens (On pointe directement les fichiers .lib)
target_link_libraries(${PROJECT_NAME} PRIVATE 
    "${FMOD_DIR}/lib/fmod_vc.lib"
    "${GLFW_DIR}/lib/glfw3.lib"
    opengl32.lib # Nécessaire pour GLFW
)

# Copie automatique des DLLs vers l'EXE (Ultra important pour l'école)
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${FMOD_DIR}/lib/fmod.dll" $<TARGET_FILE_DIR:${PROJECT_NAME}>
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${GLFW_DIR}/lib/glfw3.dll" $<TARGET_FILE_DIR:${PROJECT_NAME}> # Si tu as une dll GLFW
)