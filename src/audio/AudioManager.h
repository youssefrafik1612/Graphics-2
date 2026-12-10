#pragma once

#include <memory>
#include <string>

enum class Sfx
{
    Footstep,
    Interact,
    HitBoundary,
    ViewChange,
    SceneSwitch,
    HorrorOn,
    HorrorOff,
    LightToggle,
    Count
};

class AudioManager
{
public:
    AudioManager();
    ~AudioManager();
    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;

    bool Init();
    void Shutdown();
    bool IsAvailable() const;

    void Play(Sfx sfx, float volume = 1.0f);
    void PlayFile(const std::string& path, float volume = 1.0f);
    void PlayMusic(const std::string& path, float volume = 0.35f);
    void StopMusic();
    void SetMasterVolume(float volume);

    static const char* DefaultPath(Sfx sfx);

private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};
