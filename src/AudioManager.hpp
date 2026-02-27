#pragma once
#include <string>
#include <fmod.hpp>
#include <fmod_errors.h>
#include <iostream>

class AudioManager {
public:
    AudioManager() = default;
    ~AudioManager();

    bool init();
    void update();
    void shutdown();

    void play2DSound(const std::string& path);
    void setMasterVolume(float vol);

private:
    FMOD::System* m_system = nullptr;
    FMOD::ChannelGroup* m_masterGroup = nullptr;
};