#include "AudioManager.hpp"

#include <algorithm>
#include <iostream>

namespace {
constexpr int kMaxChannels = 512;
}

bool AudioManager::initialize() {
    if (FMOD::System_Create(&system_) != FMOD_OK || system_ == nullptr) {
        std::cerr << "[Audio] Failed to create FMOD system.\n";
        return false;
    }

    if (system_->init(kMaxChannels, FMOD_INIT_NORMAL, nullptr) != FMOD_OK) {
        std::cerr << "[Audio] Failed to initialize FMOD system.\n";
        cleanup();
        return false;
    }

    if (system_->getMasterChannelGroup(&masterGroup_) != FMOD_OK) {
        std::cerr << "[Audio] Failed to get master channel group.\n";
        cleanup();
        return false;
    }

    return true;
}

void AudioManager::update() const {
    if (system_ != nullptr) {
        system_->update();
    }
}

void AudioManager::setMasterVolume(float volume) {
    if (masterGroup_ == nullptr) {
        return;
    }

    const float clampedVolume = std::clamp(volume, 0.0f, 1.0f);
    masterGroup_->setVolume(clampedVolume);
}

bool AudioManager::playTestSound(const std::string& filePath) {
    if (system_ == nullptr) {
        return false;
    }

    if (testSound_ == nullptr || loadedPath_ != filePath) {
        if (testSound_ != nullptr) {
            testSound_->release();
            testSound_ = nullptr;
        }

        if (system_->createSound(filePath.c_str(), FMOD_DEFAULT, nullptr, &testSound_) != FMOD_OK) {
            std::cerr << "[Audio] Failed to load sound: " << filePath << "\n";
            return false;
        }

        loadedPath_ = filePath;
    }

    FMOD::Channel* channel = nullptr;
    return system_->playSound(testSound_, nullptr, false, &channel) == FMOD_OK;
}

void AudioManager::cleanup() {
    if (testSound_ != nullptr) {
        testSound_->release();
        testSound_ = nullptr;
    }

    if (system_ != nullptr) {
        system_->close();
        system_->release();
        system_ = nullptr;
    }

    masterGroup_ = nullptr;
    loadedPath_.clear();
}
