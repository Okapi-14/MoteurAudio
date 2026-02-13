#include "AudioManager.hpp"
#include <fmod.hpp>
#include <fmod_errors.h>
#include <iostream>

void AudioManager::init() {
    FMOD_RESULT result = FMOD::System_Create(&fmodSystem);
    if (result != FMOD_OK) return;

    result = fmodSystem->init(512, FMOD_INIT_NORMAL, nullptr);
    if (result == FMOD_OK) {
        std::cout << "FMOD Initialise !" << std::endl;
    }
}

void AudioManager::setMasterVolume(float volume) {
    FMOD::ChannelGroup* masterGroup;
    if (fmodSystem->getMasterChannelGroup(&masterGroup) == FMOD_OK) {
        masterGroup->setVolume(volume);
    }
}

void AudioManager::play2DSound(const std::string& path) {
    FMOD::Sound* sound;
    fmodSystem->createSound(path.c_str(), FMOD_DEFAULT, nullptr, &sound);
    fmodSystem->playSound(sound, nullptr, false, nullptr);
}

void AudioManager::update() {
    fmodSystem->update();
}