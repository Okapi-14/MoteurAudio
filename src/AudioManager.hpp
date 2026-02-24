#pragma once

#include <fmod.hpp>
#include <string>

class AudioManager {
public:
    bool initialize();
    void update() const;
    void setMasterVolume(float volume);
    bool playTestSound(const std::string& filePath);
    void cleanup();

private:
    FMOD::System* system_ = nullptr;
    FMOD::ChannelGroup* masterGroup_ = nullptr;
    FMOD::Sound* testSound_ = nullptr;
    std::string loadedPath_;
};
