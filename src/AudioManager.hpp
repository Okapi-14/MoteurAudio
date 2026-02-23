#pragma once
#include <string>
#include <vector>

namespace FMOD {
    class System;
    class Sound;
    class Channel;
    class ChannelGroup;
}

class AudioManager {
public:
    bool init();
    void shutdown();
    void update();

    void setMasterVolume(float volume);
    void play2DSound(const std::string& path);

private:
    FMOD::System* fmodSystem = nullptr;
    FMOD::ChannelGroup* masterGroup = nullptr;
    bool initialized = false;
};
