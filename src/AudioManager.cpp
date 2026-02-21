#include "AudioManager.hpp"

#include <fmod.hpp>
#include <fmod_errors.h>

#include <iostream>

AudioManager::~AudioManager() {
    if (m_system) {
        m_system->close();
        m_system->release();
        m_system = nullptr;
        m_masterGroup = nullptr;
    }
}

void AudioManager::init() {
    FMOD_RESULT result = FMOD::System_Create(&m_system);
    if (result != FMOD_OK || !m_system) {
        std::cerr << "FMOD::System_Create failed: " << FMOD_ErrorString(result) << "\n";
        return;
    }

    result = m_system->init(512, FMOD_INIT_NORMAL, nullptr);
    if (result != FMOD_OK) {
        std::cerr << "FMOD init failed: " << FMOD_ErrorString(result) << "\n";
        return;
    }

    result = m_system->getMasterChannelGroup(&m_masterGroup);
    if (result != FMOD_OK) {
        std::cerr << "FMOD getMasterChannelGroup failed: " << FMOD_ErrorString(result) << "\n";
    }
}

void AudioManager::play2DSound(const std::string& path) {
    if (!m_system) {
        return;
    }

    FMOD::Sound* sound = nullptr;
    FMOD_RESULT result = m_system->createSound(path.c_str(), FMOD_DEFAULT, nullptr, &sound);
    if (result != FMOD_OK || !sound) {
        std::cerr << "FMOD createSound failed for " << path << ": " << FMOD_ErrorString(result) << "\n";
        return;
    }

    result = m_system->playSound(sound, nullptr, false, nullptr);
    if (result != FMOD_OK) {
        std::cerr << "FMOD playSound failed: " << FMOD_ErrorString(result) << "\n";
    }

    sound->release();
}

void AudioManager::setMasterVolume(float vol) {
    if (!m_masterGroup) {
        return;
    }

    FMOD_RESULT result = m_masterGroup->setVolume(vol);
    if (result != FMOD_OK) {
        std::cerr << "FMOD setVolume failed: " << FMOD_ErrorString(result) << "\n";
    }
}

void AudioManager::update() {
    if (!m_system) {
        return;
    }

    FMOD_RESULT result = m_system->update();
    if (result != FMOD_OK) {
        std::cerr << "FMOD update failed: " << FMOD_ErrorString(result) << "\n";
    }
}
