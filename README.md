# 🔊 Fuji Engine : moteur audio

Petit outil audio en **C++20**, réalisé en projet d'école (2e année, février 2026).
Il pose les bases d'un éditeur façon Unreal : une fenêtre avec des panneaux détachables, et un mixer qui pilote **FMOD**.

## Ce qu'il fait

- Fenêtre **GLFW + OpenGL 3** avec une interface **Dear ImGui** en mode docking (panneaux *Audio Mixer*, *Content Browser*, *Viewport*).
- **AudioManager** : initialise FMOD (512 canaux), joue des sons 2D, règle le volume master via le channel group principal.
- **InputManager** : état des touches à partir des callbacks GLFW (Échap pour quitter).
- Build **CMake**, avec copie automatique des DLL FMOD et GLFW à côté de l'exécutable.

## Architecture

```
main.cpp ──> Core (fenêtre, boucle, UI ImGui)
               ├── AudioManager (FMOD)
               └── InputManager (clavier)
```

## Compiler (Windows, Visual Studio)

```
cmake -S . -B build
cmake --build build --config Release
```

Puis lancer `build/Release/MoteurAudio_G5.exe` depuis la racine du projet, pour qu'il trouve `assets/sounds/`.

## Technos

C++20 · CMake · FMOD Core API · GLFW · OpenGL 3 · Dear ImGui
