#include "core/Application.h"

#include "core/Config.h"
#include "core/Paths.h"
#include "interaction/Interactable.h"
#include "scene/scenes/BackstageScene.h"
#include "scene/scenes/BigTopScene.h"

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    // Writes the current back buffer to a 24-bit .bmp file (no image library needed).
    bool SaveFramebufferBMP(const std::string& path, int w, int h)
    {
        if (w <= 0 || h <= 0) return false;
        std::vector<unsigned char> pixels(static_cast<size_t>(w) * h * 3);
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        glReadBuffer(GL_BACK);
        glReadPixels(0, 0, w, h, GL_BGR, GL_UNSIGNED_BYTE, pixels.data());  // bottom-up rows, like BMP

        const uint32_t rowSize = (static_cast<uint32_t>(w) * 3 + 3) & ~3u;   // rows padded to 4 bytes
        const uint32_t dataSize = rowSize * static_cast<uint32_t>(h);
        unsigned char header[54] = { 'B', 'M' };
        auto put32 = [&header](int offset, uint32_t v) {
            for (int i = 0; i < 4; ++i) header[offset + i] = static_cast<unsigned char>((v >> (8 * i)) & 0xFF);
        };
        put32(2, 54 + dataSize);                  // file size
        put32(10, 54);                            // pixel data offset
        put32(14, 40);                            // info header size
        put32(18, static_cast<uint32_t>(w));
        put32(22, static_cast<uint32_t>(h));
        header[26] = 1;                           // planes
        header[28] = 24;                          // bits per pixel
        put32(34, dataSize);

        std::ofstream file(path, std::ios::binary);
        if (!file) return false;
        file.write(reinterpret_cast<const char*>(header), sizeof(header));
        std::vector<char> row(rowSize, 0);
        for (int y = 0; y < h; ++y)
        {
            std::memcpy(row.data(), &pixels[static_cast<size_t>(y) * w * 3], static_cast<size_t>(w) * 3);
            file.write(row.data(), rowSize);
        }
        return static_cast<bool>(file);
    }
}

int Application::Run(int argc, char** argv)
{
    for (int i = 1; i + 1 < argc; ++i)
    {
        if (std::strcmp(argv[i], "--frames") == 0)     m_frameLimit = std::atol(argv[i + 1]);
        if (std::strcmp(argv[i], "--screenshot") == 0) m_screenshotPath = argv[i + 1];
        if (std::strcmp(argv[i], "--scene") == 0)      m_startScene = std::atoi(argv[i + 1]) - 1;
        if (std::strcmp(argv[i], "--view") == 0)       m_startView = argv[i + 1];
    }

    if (!Init(argc > 0 ? argv[0] : nullptr))
    {
        Shutdown();
        return 1;
    }
    if (m_startScene > 0) SwitchScene(m_startScene);  // --scene 2 starts Backstage directly
    if (m_startView == "third") m_camera.SetViewMode(ViewMode::ThirdPerson);
    if (m_startView == "top")   m_camera.SetViewMode(ViewMode::Top);
    if (m_startView == "front") m_camera.SetViewMode(ViewMode::Front);
    if (m_startView == "side")  m_camera.SetViewMode(ViewMode::Side);

    long frame = 0;
    double last = glfwGetTime();
    while (!m_window.ShouldClose())
    {
        const double now = glfwGetTime();
        float dt = static_cast<float>(now - last);
        last = now;
        if (dt > Config::kMaxDeltaTime) dt = Config::kMaxDeltaTime;  // after a hitch, don't teleport
        m_time += dt;

        m_window.PollEvents();
        m_input.Update(m_window.Handle());

        HandleGlobalKeys();
        Update(dt);
        if (!m_window.IsMinimized()) Render();

        ++frame;
        const bool lastFrame = m_frameLimit > 0 && frame >= m_frameLimit;
        if (lastFrame && !m_screenshotPath.empty())
        {
            const bool saved = SaveFramebufferBMP(m_screenshotPath, m_window.FramebufferWidth(), m_window.FramebufferHeight());
            std::cout << (saved ? "[App] screenshot saved: " : "[App] screenshot FAILED: ") << m_screenshotPath << "\n";
        }

        m_window.SwapBuffers();
        UpdateWindowTitle(dt);

        if (lastFrame) m_window.RequestClose();
    }

    Shutdown();
    return 0;
}

bool Application::Init(const char* argv0)
{
    if (!Paths::Init(argv0)) return false;
    if (!m_window.Create(Config::kWindowWidth, Config::kWindowHeight, Config::kWindowTitle, Config::kVSync)) return false;
    if (!m_renderer.Init()) return false;
    if (!m_hud.Init()) std::cerr << "[App] HUD could not be initialised (continuing without it)\n";
    m_audio.Init();  // optional: without a device the game runs silently

    // ---- scenes (both stay loaded, so switching is instant) ----
    m_scenes.Add(std::unique_ptr<Scene>(new BigTopScene()));     // key 1
    m_scenes.Add(std::unique_ptr<Scene>(new BackstageScene()));  // key 2
    m_scenes.LoadAll(m_resources);
    m_scenes.ValidateRequirements();
    m_savedPlayers.assign(static_cast<size_t>(m_scenes.Count()), SavedPlayer());

    // ---- player ----
    m_player.SetModel(m_resources.GetModel(Config::kPlayerModelPath));
    const Scene& scene = m_scenes.Current();
    m_player.Spawn(scene.GetSpawnPosition(), scene.GetSpawnYaw());

    // ---- module hooks ----
    m_interactions.onStarted = [this](SceneObject& obj) {
        const Interactable* it = obj.GetInteractable();
        if (it && !it->Settings().sound.empty()) m_audio.PlayFile(it->Settings().sound);
        else m_audio.Play(Sfx::Interact);
    };

    m_audio.PlayMusic(scene.GetMusicPath());
    PrintControls();
    return true;
}

void Application::Shutdown()
{
    // GPU resources first, while the context still exists.
    m_audio.Shutdown();
    m_hud.Release();
    m_renderer.Release();
    m_resources.ReleaseAll();
    m_window.Destroy();
}

void Application::HandleGlobalKeys()
{
    const Input& in = m_input;

    if (in.WasPressed(Keys::Quit)) m_window.RequestClose();

    // Scenes: free choice, any time, any order.
    if (in.WasPressed(Keys::Scene1)) SwitchScene(0);
    if (in.WasPressed(Keys::Scene2)) SwitchScene(1);

    // The 4 view buttons: keyboard ...
    if (in.WasPressed(Keys::ViewTop))         ApplyHUDAction(HUDAction::ViewTop);
    if (in.WasPressed(Keys::ViewFront))       ApplyHUDAction(HUDAction::ViewFront);
    if (in.WasPressed(Keys::ViewSide))        ApplyHUDAction(HUDAction::ViewSide);
    if (in.WasPressed(Keys::ViewPerspective)) ApplyHUDAction(HUDAction::ViewPerspective);
    // ... or mouse clicks on the on-screen buttons.
    ApplyHUDAction(m_hud.HandleMouse(in));

    // Horror: one key, any scene, any time.
    if (in.WasPressed(Keys::Horror))
    {
        m_horror.Toggle();
        m_audio.Play(m_horror.IsActive() ? Sfx::HorrorOn : Sfx::HorrorOff);
        m_hud.ShowMessage(m_horror.IsActive() ? "HORROR ON" : "Horror off");
    }

    // Interaction: only does something inside an object's distance + angle.
    if (in.WasPressed(Keys::Interact))
        m_interactions.TryInteract(m_player, m_scenes.Current(), m_camera);

    // Light keys (WP3 decides what they do).
    m_scenes.Current().Lights().HandleInput(in);

    if (in.WasPressed(Keys::ToggleHelp))   m_showHelp = !m_showHelp;
    if (in.WasPressed(Keys::ToggleGizmos)) m_renderer.showLightGizmos = !m_renderer.showLightGizmos;
}

void Application::Update(float dt)
{
    Scene& scene = m_scenes.Current();

    // 1) Player (frozen while the camera shows an interaction).
    if (!m_interactions.IsBusy())
    {
        m_player.Update(m_input, dt, scene);
        m_interactions.UpdateHover(m_player, scene);
    }

    // 2) Scene life + interactions.
    scene.Update(dt, m_time);
    m_interactions.Update(dt, m_camera);

    // 3) Horror: objects, lights, camera.
    m_horror.Update(dt);
    m_horror.ApplyToObjects(scene, dt);
    scene.Lights().SetEffectParams(m_horror.GetLightEffects());
    scene.Lights().Update(dt, m_time, m_player);
    m_camera.SetShake(m_horror.GetCameraShakeOffset(), m_horror.GetCameraRollDeg());

    // 4) Camera last: it follows the player / the focused object.
    m_camera.Update(m_player, scene.GetBounds(), dt, m_window.AspectRatio());

    // 5) Sounds driven by what happened this frame.
    const bool hitting = m_player.HitBoundaryThisFrame();
    if (hitting && !m_wasHittingBoundary) m_audio.Play(Sfx::HitBoundary);
    m_wasHittingBoundary = hitting;

    if (m_player.IsMoving() && !m_interactions.IsBusy())
    {
        m_footstepTimer -= dt;
        if (m_footstepTimer <= 0.0f)
        {
            m_audio.Play(Sfx::Footstep, 0.6f);
            m_footstepTimer = Config::kFootstepInterval;
        }
    }
    else
    {
        m_footstepTimer = 0.0f;
    }

    m_hud.Update(dt);
}

void Application::Render()
{
    const int w = m_window.FramebufferWidth();
    const int h = m_window.FramebufferHeight();
    const Scene& scene = m_scenes.Current();

    m_renderer.BeginFrame(w, h, scene.GetClearColor());
    m_renderer.DrawWorld(scene, m_player, m_camera, m_horror);
    if (m_renderer.showLightGizmos) m_renderer.DrawLightGizmos(scene, m_camera);

    HUDState state;
    state.sceneName = scene.GetName();
    state.viewMode = m_camera.GetViewMode();
    state.horrorOn = m_horror.IsActive();
    state.prompt = m_interactions.GetPrompt();
    state.showHelp = m_showHelp;
    state.fps = m_fps;
    m_hud.Layout(w, h);
    m_hud.Draw(state, w, h);
}

void Application::SwitchScene(int index)
{
    if (index < 0 || index >= m_scenes.Count() || index == m_scenes.CurrentIndex()) return;

    // Leave the current scene cleanly: stop any interaction, reset its objects,
    // remember where the player stood.
    m_interactions.Cancel(m_camera);
    Scene& oldScene = m_scenes.Current();
    SavedPlayer& saved = m_savedPlayers[static_cast<size_t>(m_scenes.CurrentIndex())];
    saved.position = m_player.GetPosition();
    saved.yaw = m_player.GetYaw();
    saved.valid = true;
    m_horror.ResetObjects(oldScene);
    oldScene.ResetAllAnimations();

    if (!m_scenes.SwitchTo(index)) return;

    Scene& newScene = m_scenes.Current();
    const SavedPlayer& back = m_savedPlayers[static_cast<size_t>(index)];
    if (back.valid) m_player.Spawn(back.position, back.yaw);
    else            m_player.Spawn(newScene.GetSpawnPosition(), newScene.GetSpawnYaw());

    m_audio.Play(Sfx::SceneSwitch);
    m_audio.PlayMusic(newScene.GetMusicPath());
    m_hud.ShowMessage(newScene.GetName());
}

void Application::ApplyHUDAction(HUDAction action)
{
    switch (action)
    {
    case HUDAction::None:            return;
    case HUDAction::ViewTop:         m_camera.PressViewButton(ViewMode::Top); break;
    case HUDAction::ViewFront:       m_camera.PressViewButton(ViewMode::Front); break;
    case HUDAction::ViewSide:        m_camera.PressViewButton(ViewMode::Side); break;
    case HUDAction::ViewPerspective: m_camera.PressPerspectiveButton(); break;
    }
    m_audio.Play(Sfx::ViewChange);
    m_hud.ShowMessage(ViewModeName(m_camera.GetViewMode()), 1.2f);
}

void Application::UpdateWindowTitle(float dt)
{
    m_titleTimer += dt;
    ++m_titleFrames;
    if (m_titleTimer < 0.5f) return;

    m_fps = static_cast<float>(m_titleFrames) / m_titleTimer;
    m_titleTimer = 0.0f;
    m_titleFrames = 0;

    std::ostringstream title;
    title << Config::kWindowTitle << "  |  " << m_scenes.Current().GetName()
          << "  |  " << ViewModeName(m_camera.GetViewMode())
          << (m_horror.IsActive() ? "  |  HORROR" : "")
          << "  |  " << std::fixed << std::setprecision(0) << m_fps << " FPS";
    m_window.SetTitle(title.str());
}

void Application::PrintControls() const
{
    std::cout <<
        "Controls\n"
        "  W A S D       move            Arrow keys   turn / look up-down\n"
        "  E             interact        1 / 2        switch scene\n"
        "  Z X C         Top / Front / Side view      V   1st <-> 3rd person\n"
        "  H             horror on/off   F            flashlight\n"
        "  + / -         light brightness  B colour   L auto lights   K sun\n"
        "  G             light gizmos    F1           help        Esc  quit\n";
}
