#include "AudioManager.hpp"

AudioManager::~AudioManager() { shutdown(); }

bool AudioManager::init() {
    if (FMOD::System_Create(&m_system) != FMOD_OK) return false;
    if (m_system->init(512, FMOD_INIT_NORMAL, nullptr) != FMOD_OK) return false;
    m_system->getMasterChannelGroup(&m_masterGroup);
    return true;
}

void AudioManager::update() { if (m_system) m_system->update(); }

void AudioManager::play2DSound(const std::string& path) {
    if (!m_system) return;
    FMOD::Sound* sound = nullptr;
    if (m_system->createSound(path.c_str(), FMOD_DEFAULT, nullptr, &sound) == FMOD_OK) {
        m_system->playSound(sound, nullptr, false, nullptr);
        sound->release();
    }
    else {
        std::cerr << "Erreur: Impossible de lire " << path << std::endl;
    }
}

void AudioManager::setMasterVolume(float vol) {
    if (m_masterGroup) {
        m_masterGroup->setVolume(vol);
        std::cout << "Volume FMOD réglé sur : " << vol << std::endl;
    }
}

void AudioManager::shutdown() {
    if (m_system) {
        m_system->close();
        m_system->release();
        m_system = nullptr;
    }
}