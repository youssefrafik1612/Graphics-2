#pragma once
// =====================================================================
//  AudioManager.h  -  BONUS: sound effects + background music
//  (5 different sounds needed for the bonus), using miniaudio
//  (src/vendor/miniaudio.h). Plays .wav / .mp3 / .flac.
//
//  Missing files are skipped (warned once), so the game runs fine
//  before the sounds exist. Expected paths: DefaultPath(Sfx).
//  Owner: WP4 (Circus Scenes & Audio)
// =====================================================================
#include <memory>
#include <string>

enum class Sfx
{
    Footstep,     // player movement
    Interact,     // object interaction (if the object has no sound of its own)
    HitBoundary,  // walking into the room's boundary
    ViewChange,   // camera view buttons
    SceneSwitch,  // switching scenes
    HorrorOn,     // horror toggle on
    HorrorOff,    // horror toggle off
    LightToggle,  // light key presses
    Count
};

class AudioManager
{
public:
    AudioManager();
    ~AudioManager();
    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;

    bool Init();      // false = no audio device (the game keeps running silently)
    void Shutdown();
    bool IsAvailable() const;

    void Play(Sfx sfx, float volume = 1.0f);                         // one-shot from DefaultPath(sfx)
    void PlayFile(const std::string& path, float volume = 1.0f);    // one-shot, project-relative path
    void PlayMusic(const std::string& path, float volume = 0.35f);  // looping track (replaces the current one)
    void StopMusic();
    void SetMasterVolume(float volume);                             // 0..1

    static const char* DefaultPath(Sfx sfx);

private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};
