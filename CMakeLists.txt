cmake_minimum_required(VERSION 3.10)
project(MonMoteurAudio)

# 1. Utiliser le standard C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 2. Définir où se trouve FMOD (chemin relatif au projet)
set(FMOD_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/fmod")

# 3. Créer l'exécutable
add_executable(${PROJECT_NAME} src/main.cpp)

# 4. Inclure les fichiers .h de FMOD
target_include_directories(${PROJECT_NAME} PRIVATE "${FMOD_DIR}/include")

# 5. Lier le fichier .lib de FMOD
target_link_libraries(${PROJECT_NAME} PRIVATE "${FMOD_DIR}/lib/fmod_vc.lib")

# 6. ASTUCE ÉCOLE : Copier la DLL automatiquement à côté de l'EXE
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${FMOD_DIR}/lib/fmod.dll"
    $<TARGET_FILE_DIR:${PROJECT_NAME}>)