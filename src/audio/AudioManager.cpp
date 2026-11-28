#include "audio/AudioManager.h"

#include "core/Paths.h"

#include <iostream>
#include <set>
#include <vector>

// miniaudio is a single header in src/vendor. If someone deletes it, the
// project still compiles and simply has no sound.
#if defined(__has_include)
#  if __has_include(<miniaudio.h>)
#    define P2_HAVE_MINIAUDIO 1
#  endif
#endif

#ifdef P2_HAVE_MINIAUDIO
#  ifndef NOMINMAX
#    define NOMINMAX
#  endif
#  define MINIAUDIO_IMPLEMENTATION
#  define MA_NO_ENCODING
#  define MA_NO_GENERATION
#  include <miniaudio.h>
#endif

struct AudioManager::Impl
{
#ifdef P2_HAVE_MINIAUDIO
    ma_engine                              engine{};
    bool                                   ready = false;
    std::unique_ptr<ma_sound>              music;
    std::vector<std::unique_ptr<ma_sound>> oneShots;
#endif
    std::set<std::string>                  warned;

    void WarnOnce(const std::string& path, const char* why)
    {
        if (warned.insert(path).second)
            std::cerr << "[Audio] " << why << ": " << path << "\n";
    }
};

AudioManager::AudioManager() : m_impl(new Impl()) {}

AudioManager::~AudioManager()
{
    Shutdown();
}

bool AudioManager::Init()
{
#ifdef P2_HAVE_MINIAUDIO
    if (m_impl->ready) return true;
    if (ma_engine_init(nullptr, &m_impl->engine) != MA_SUCCESS)
    {
        std::cerr << "[Audio] no audio device - running without sound\n";
        return false;
    }
    m_impl->ready = true;
    return true;
#else
    std::cerr << "[Audio] miniaudio.h not found - running without sound\n";
    return false;
#endif
}

void AudioManager::Shutdown()
{
#ifdef P2_HAVE_MINIAUDIO
    if (!m_impl || !m_impl->ready) return;
    for (auto& s : m_impl->oneShots) ma_sound_uninit(s.get());
    m_impl->oneShots.clear();
    if (m_impl->music)
    {
        ma_sound_uninit(m_impl->music.get());
        m_impl->music.reset();
    }
    ma_engine_uninit(&m_impl->engine);
    m_impl->ready = false;
#endif
}

bool AudioManager::IsAvailable() const
{
#ifdef P2_HAVE_MINIAUDIO
    return m_impl->ready;
#else
    return false;
#endif
}

void AudioManager::Play(Sfx sfx, float volume)
{
    PlayFile(DefaultPath(sfx), volume);
}

void AudioManager::PlayFile(const std::string& path, float volume)
{
#ifdef P2_HAVE_MINIAUDIO
    if (!m_impl->ready || path.empty()) return;
    if (!Paths::Exists(path)) { m_impl->WarnOnce(path, "sound file missing (skipped)"); return; }

    // Free one-shots that have finished playing.
    auto& list = m_impl->oneShots;
    for (auto it = list.begin(); it != list.end();)
    {
        if (ma_sound_at_end(it->get())) { ma_sound_uninit(it->get()); it = list.erase(it); }
        else ++it;
    }

    std::unique_ptr<ma_sound> sound(new ma_sound());
    const std::string full = Paths::Resolve(path);
    if (ma_sound_init_from_file(&m_impl->engine, full.c_str(), MA_SOUND_FLAG_DECODE, nullptr, nullptr, sound.get()) != MA_SUCCESS)
    {
        m_impl->WarnOnce(path, "could not decode sound");
        return;
    }
    ma_sound_set_volume(sound.get(), volume);
    ma_sound_start(sound.get());
    list.push_back(std::move(sound));
#else
    (void)path;
    (void)volume;
#endif
}

void AudioManager::PlayMusic(const std::string& path, float volume)
{
#ifdef P2_HAVE_MINIAUDIO
    if (!m_impl->ready || path.empty()) return;
    StopMusic();
    if (!Paths::Exists(path)) { m_impl->WarnOnce(path, "music file missing (skipped)"); return; }

    std::unique_ptr<ma_sound> music(new ma_sound());
    const std::string full = Paths::Resolve(path);
    if (ma_sound_init_from_file(&m_impl->engine, full.c_str(), MA_SOUND_FLAG_STREAM, nullptr, nullptr, music.get()) != MA_SUCCESS)
    {
        m_impl->WarnOnce(path, "could not open music");
        return;
    }
    ma_sound_set_looping(music.get(), MA_TRUE);
    ma_sound_set_volume(music.get(), volume);
    ma_sound_start(music.get());
    m_impl->music = std::move(music);
#else
    (void)path;
    (void)volume;
#endif
}

void AudioManager::StopMusic()
{
#ifdef P2_HAVE_MINIAUDIO
    if (!m_impl->music) return;
    ma_sound_stop(m_impl->music.get());
    ma_sound_uninit(m_impl->music.get());
    m_impl->music.reset();
#endif
}

void AudioManager::SetMasterVolume(float volume)
{
#ifdef P2_HAVE_MINIAUDIO
    if (m_impl->ready) ma_engine_set_volume(&m_impl->engine, volume);
#else
    (void)volume;
#endif
}

const char* AudioManager::DefaultPath(Sfx sfx)
{
    switch (sfx)
    {
    case Sfx::Footstep:    return "assets/sounds/footstep.wav";
    case Sfx::Interact:    return "assets/sounds/interact.wav";
    case Sfx::HitBoundary: return "assets/sounds/bump.wav";
    case Sfx::ViewChange:  return "assets/sounds/click.wav";
    case Sfx::SceneSwitch: return "assets/sounds/whoosh.wav";
    case Sfx::HorrorOn:    return "assets/sounds/horror_on.wav";
    case Sfx::HorrorOff:   return "assets/sounds/horror_off.wav";
    case Sfx::LightToggle: return "assets/sounds/switch.wav";
    default:               return "";
    }
}
