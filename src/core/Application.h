#pragma once

#include "audio/AudioManager.h"
#include "camera/CameraController.h"
#include "core/Input.h"
#include "core/ResourceManager.h"
#include "core/Window.h"
#include "effects/HorrorEffect.h"
#include "interaction/InteractionSystem.h"
#include "player/Player.h"
#include "render/Renderer.h"
#include "scene/SceneManager.h"
#include "ui/HUD.h"

#include <glm/glm.hpp>
#include <string>
#include <vector>

class Application
{
public:

    int Run(int argc, char** argv);

    bool AuditInit(const char* argv0);
    void AuditShutdown();
    void AuditFrame(float dt, bool render);
    Input& AuditInput() { return m_input; }
    Player& AuditPlayer() { return m_player; }
    CameraController& AuditCamera() { return m_camera; }
    InteractionSystem& AuditInteractions() { return m_interactions; }
    HorrorEffect& AuditHorror() { return m_horror; }
    SceneManager& AuditScenes() { return m_scenes; }
    HUD& AuditHUD() { return m_hud; }
    Window& AuditWindow() { return m_window; }
    Renderer& AuditRenderer() { return m_renderer; }
    AudioManager& AuditAudio() { return m_audio; }
    void AuditHandleGlobalKeys() { HandleGlobalKeys(); }
    void AuditSwitchScene(int index) { SwitchScene(index); }
    void AuditApplyHUDAction(HUDAction action) { ApplyHUDAction(action); }
    bool AuditSaveScreenshot(const std::string& path);

private:
    bool Init(const char* argv0);
    void Shutdown();

    void HandleGlobalKeys();
    void Update(float dt);
    void Render();
    void SwitchScene(int index);
    void ApplyHUDAction(HUDAction action);
    void UpdateWindowTitle(float dt);
    void PrintControls() const;

    Window            m_window;
    Input             m_input;
    ResourceManager   m_resources;
    Renderer          m_renderer;
    SceneManager      m_scenes;
    Player            m_player;
    CameraController  m_camera;
    InteractionSystem m_interactions;
    HorrorEffect      m_horror;
    HUD               m_hud;
    AudioManager      m_audio;

    struct SavedPlayer
    {
        glm::vec3 position{0.0f};
        float     yaw = -90.0f;
        bool      valid = false;
    };
    std::vector<SavedPlayer> m_savedPlayers;

    float m_time = 0.0f;
    float m_footstepTimer = 0.0f;
    bool  m_wasHittingBoundary = false;
    bool  m_showHelp = false;
    float m_titleTimer = 0.0f;
    int   m_titleFrames = 0;
    float m_fps = 0.0f;
    int         m_startScene = 0;
    std::string m_startView;
    long        m_frameLimit = -1;
    std::string m_screenshotPath;
};
