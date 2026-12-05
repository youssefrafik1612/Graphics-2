#pragma once
// =====================================================================
//  Config.h  -  every tunable number and EVERY key binding in one place.
//  Owner: WP1 (Player, Camera & Core). Anyone may ADD a constant here. Tell the team
//  before CHANGING a key, so two features never share the same key.
// =====================================================================
#include "core/GL.h"

namespace Config
{
    // ---- window ----
    constexpr int         kWindowWidth  = 1280;
    constexpr int         kWindowHeight = 720;
    constexpr const char* kWindowTitle  = "The Last Show - Haunted Circus";  // TODO(team): final game name
    constexpr bool        kVSync        = true;

    // ---- timing ----
    constexpr float kMaxDeltaTime = 0.1f;   // clamp dt after a hitch (window drag, breakpoint)

    // ---- player ----
    // The visitor who sneaks into the closed circus at night (a human model, ~1.8 m).
    constexpr const char* kPlayerModelPath = "assets/models/player/player.obj";
    constexpr float kPlayerMoveSpeed   = 3.0f;   // metres per second
    constexpr float kPlayerSprintMul   = 1.8f;   // speed multiplier while Keys::Sprint is held
    constexpr float kPlayerTurnSpeed   = 90.0f;  // degrees per second (arrow left/right)
    constexpr float kPlayerPitchSpeed  = 60.0f;  // degrees per second (arrow up/down)
    constexpr float kPlayerMaxPitch    = 80.0f;  // look up/down limit in degrees
    constexpr float kPlayerEyeHeight   = 1.6f;   // metres above the floor
    constexpr float kPlayerRadius      = 0.3f;   // boundary / collision margin in metres
    constexpr float kPlayerModelHeight = 1.8f;   // the player model is scaled to this height

    // ---- camera ----
    constexpr float kFovDeg        = 60.0f;
    constexpr float kNearPlane     = 0.05f;
    constexpr float kFarPlane      = 200.0f;
    constexpr float kFocusMoveTime = 0.8f;   // seconds to fly to / from an interaction pose

    // ---- interaction ----
    constexpr float kDefaultTriggerDistance = 2.0f;   // metres
    constexpr float kDefaultTriggerAngleDeg = 35.0f;  // half-angle of the "looking at it" cone
    constexpr float kDefaultInteractionTime = 3.0f;   // seconds the animation plays

    // ---- horror ----
    constexpr float kHorrorFadeSpeed = 1.5f;  // Amount units per second (0 -> 1 in ~0.7 s)

    // ---- audio ----
    constexpr float kFootstepInterval = 0.45f; // seconds between footstep sounds while walking
}

// Key bindings (GLFW key codes). The 4 view buttons can also be clicked with the mouse.
namespace Keys
{
    // movement (Player - WP1)
    constexpr int Forward   = GLFW_KEY_W;
    constexpr int Backward  = GLFW_KEY_S;
    constexpr int Left      = GLFW_KEY_A;
    constexpr int Right     = GLFW_KEY_D;
    constexpr int TurnLeft  = GLFW_KEY_LEFT;
    constexpr int TurnRight = GLFW_KEY_RIGHT;
    constexpr int LookUp    = GLFW_KEY_UP;
    constexpr int LookDown  = GLFW_KEY_DOWN;
    constexpr int Sprint    = GLFW_KEY_LEFT_SHIFT;

    // interaction (WP2)
    constexpr int Interact = GLFW_KEY_E;

    // scenes: free choice, any order, any time (Application)
    constexpr int Scene1 = GLFW_KEY_1;
    constexpr int Scene2 = GLFW_KEY_2;

    // view buttons (CameraController - WP1, HUD - WP2)
    constexpr int ViewTop         = GLFW_KEY_Z;
    constexpr int ViewFront       = GLFW_KEY_X;
    constexpr int ViewSide        = GLFW_KEY_C;
    constexpr int ViewPerspective = GLFW_KEY_V;  // 1st <-> 3rd person, or back from Top/Front/Side

    // lighting (LightManager - WP3)
    constexpr int Flashlight    = GLFW_KEY_F;      // spotlight on/off
    constexpr int LightBrighter = GLFW_KEY_EQUAL;  // '+' key
    constexpr int LightDimmer   = GLFW_KEY_MINUS;  // '-' key
    constexpr int LightColor    = GLFW_KEY_B;      // cycle point-light colour preset
    constexpr int LightAuto     = GLFW_KEY_L;      // automatic light animation on/off
    constexpr int SunToggle     = GLFW_KEY_K;      // directional light on/off

    // horror (HorrorEffect - WP3)
    constexpr int Horror = GLFW_KEY_H;

    // misc
    constexpr int ToggleHelp   = GLFW_KEY_F1;
    constexpr int ToggleGizmos = GLFW_KEY_G;      // small cubes showing where lights are
    constexpr int Quit         = GLFW_KEY_ESCAPE;
}
