cmake_minimum_required(VERSION 3.10)
project(MoteurG5_AudioInput)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Chemins relatifs
set(FMOD_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/fmod")
set(GLFW_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/glfw")

# Liste des fichiers sources
add_executable(${PROJECT_NAME} 
    src/main.cpp 
    src/AudioManager.cpp 
    src/AudioManager.hpp
    src/InputManager.cpp
    src/InputManager.hpp
)

# Dossiers d'inclusion
target_include_directories(${PROJECT_NAME} PRIVATE 
    "${FMOD_DIR}/include"
    "${GLFW_DIR}/include"
)

# Liens vers les bibliothèques
target_link_libraries(${PROJECT_NAME} PRIVATE 
    "${FMOD_DIR}/lib/fmod_vc.lib"
    "${GLFW_DIR}/lib/glfw3.lib"
    opengl32.lib
    user32.lib
    gdi32.lib
    shell32.lib
    # Bibliothèques cruciales pour corriger tes erreurs de liens :
    vcruntime.lib
    msvcrt.lib
    msvcrtd.lib  # Lib de Debug
    vcruntimed.lib # Lib de Runtime Debug
    ucrtd.lib      # Universal C Runtime Debug
    legacy_stdio_definitions.lib
)

# Gestion des conflits de bibliothèques Runtime (MSVCRT)
# On force l'utilisation de la bibliothèque de runtime dynamique
set_target_properties(${PROJECT_NAME} PROPERTIES 
    LINK_FLAGS "/NODEFAULTLIB:LIBCMT /NODEFAULTLIB:MSVCRT"
)

# Copie automatique des DLLs vers l'EXE après la compilation
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${FMOD_DIR}/lib/fmod.dll" $<TARGET_FILE_DIR:${PROJECT_NAME}>
    # Note : GLFW est souvent compilé en statique (.lib seul), 
    # donc si glfw3.dll n'existe pas dans ton dossier, cette ligne ne fera rien ou pourra être ignorée.
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${GLFW_DIR}/lib/glfw3.dll" $<TARGET_FILE_DIR:${PROJECT_NAME}> 
)