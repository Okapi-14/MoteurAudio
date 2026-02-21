#pragma once

#include <string>

namespace FMOD {
class ChannelGroup;
class System;
}

class AudioManager {
public:
    AudioManager() = default;
    ~AudioManager();

    void init();
    void update();

    void play2DSound(const std::string& path);
    void setMasterVolume(float vol);

private:
    FMOD::System* m_system = nullptr;
    FMOD::ChannelGroup* m_masterGroup = nullptr;
};
