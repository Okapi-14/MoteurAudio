#include "AudioManager.hpp"
#include <iostream>

#if MOTEUR_ENABLE_FMOD
#include <fmod.hpp>
#include <fmod_errors.h>

bool AudioManager::init() {
    FMOD_RESULT result = FMOD::System_Create(&fmodSystem);
    if (result != FMOD_OK || !fmodSystem) {
        std::cerr << "FMOD system creation failed: " << FMOD_ErrorString(result) << std::endl;
        return false;
    }

    result = fmodSystem->init(512, FMOD_INIT_NORMAL, nullptr);
    if (result != FMOD_OK) {
        std::cerr << "FMOD init failed: " << FMOD_ErrorString(result) << std::endl;
        fmodSystem->release();
        fmodSystem = nullptr;
        return false;
    }

    result = fmodSystem->getMasterChannelGroup(&masterGroup);
    if (result != FMOD_OK) {
        std::cerr << "FMOD master channel acquisition failed: " << FMOD_ErrorString(result) << std::endl;
    }

    initialized = true;
    std::cout << "FMOD initialized." << std::endl;
    return true;
}

void AudioManager::shutdown() {
    if (!fmodSystem) {
        initialized = false;
        masterGroup = nullptr;
        return;
    }

    fmodSystem->close();
    fmodSystem->release();
    fmodSystem = nullptr;
    masterGroup = nullptr;
    initialized = false;
}

void AudioManager::setMasterVolume(float volume) {
    if (!masterGroup) {
        return;
    }

    FMOD_RESULT result = masterGroup->setVolume(volume);
    if (result != FMOD_OK) {
        std::cerr << "Failed to set volume: " << FMOD_ErrorString(result) << std::endl;
    }
}

void AudioManager::play2DSound(const std::string& path) {
    if (!fmodSystem) {
        return;
    }

    FMOD::Sound* sound = nullptr;
    FMOD_RESULT result = fmodSystem->createSound(path.c_str(), FMOD_DEFAULT, nullptr, &sound);
    if (result != FMOD_OK || !sound) {
        std::cerr << "Failed to load sound '" << path << "': " << FMOD_ErrorString(result) << std::endl;
        return;
    }

    result = fmodSystem->playSound(sound, nullptr, false, nullptr);
    if (result != FMOD_OK) {
        std::cerr << "Failed to play sound: " << FMOD_ErrorString(result) << std::endl;
    }

    sound->release();
}

void AudioManager::update() {
    if (!initialized || !fmodSystem) {
        return;
    }

    FMOD_RESULT result = fmodSystem->update();
    if (result != FMOD_OK) {
        std::cerr << "FMOD update failed: " << FMOD_ErrorString(result) << std::endl;
    }
}

#else

bool AudioManager::init() {
    std::cerr << "FMOD backend disabled at build time (MOTEUR_ENABLE_FMOD=0)." << std::endl;
    initialized = false;
    return false;
}

void AudioManager::shutdown() {
    initialized = false;
}

void AudioManager::setMasterVolume(float /*volume*/) {}

void AudioManager::play2DSound(const std::string& /*path*/) {}

void AudioManager::update() {}

#endif
