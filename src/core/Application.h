#pragma once
// =====================================================================
//  Application.h  -  owns every system and runs the main loop.
//  It only WIRES modules together; features live in the modules
//  (see README.md for who owns what).
//
//  Frame: poll input -> global keys -> Update(dt) -> Render() -> swap
//  Owner: WP1 (Player, Camera & Core)
// =====================================================================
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
    // Optional arguments (handy for testing and for report screenshots):
    //   --scene 2             start in scene 2 (Backstage) instead of scene 1
    //   --view top            start in a view: third | top | front | side
    //   --frames N            quit after N frames
    //   --screenshot out.bmp  with --frames: save the last frame as a .bmp
    int Run(int argc, char** argv);

private:
    bool Init(const char* argv0);
    void Shutdown();

    void HandleGlobalKeys();               // quit, scenes, view buttons, horror, interact, lights
    void Update(float dt);                 // all simulation, in a fixed order
    void Render();                         // world, gizmos, HUD
    void SwitchScene(int index);           // any time, any order
    void ApplyHUDAction(HUDAction action); // view buttons (keys or mouse)
    void UpdateWindowTitle(float dt);      // FPS + state in the title bar
    void PrintControls() const;

    // Declared FIRST so it is destroyed LAST: it owns the OpenGL context.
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
    std::vector<SavedPlayer> m_savedPlayers;  // where the player was in each scene

    float m_time = 0.0f;
    float m_footstepTimer = 0.0f;
    bool  m_wasHittingBoundary = false;
    bool  m_showHelp = false;
    float m_titleTimer = 0.0f;
    int   m_titleFrames = 0;
    float m_fps = 0.0f;
    int         m_startScene = 0;   // --scene N (stored 0-based)
    std::string m_startView;        // --view third|top|front|side
    long        m_frameLimit = -1;  // --frames N
    std::string m_screenshotPath;   // --screenshot file.bmp
};
