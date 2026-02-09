#include <iostream>
#include <fmod.hpp>

int main() {
    FMOD::System* system = nullptr;
    FMOD_RESULT result = FMOD::System_Create(&system);

    if (result != FMOD_OK) {
        std::cout << "Erreur FMOD !" << std::endl;
        return -1;
    }

    std::cout << "FMOD est initialise avec succes sur le PC de l'ecole !" << std::endl;

    system->release();
    return 0;
}