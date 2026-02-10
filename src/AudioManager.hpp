#pragma once
#include <string>
#include <vector>

// On utilise une "forward declaration" pour éviter d'inclure FMOD ici
// Cela permet à tes collègues de compiler même s'ils n'ont pas les headers FMOD
namespace FMOD {
    class System;
    class Sound;
    class Channel;
}

class AudioManager {
public:
    AudioManager();
    ~AudioManager();

    void init();
    void update();
    void shutdown();

    // Une fonction simple pour tes collègues
    void play2DSound(const std::string& path);

private:
    FMOD::System* fmodSystem = nullptr;
    // Plus tard, on ajoutera une map pour gérer les sons chargés
};