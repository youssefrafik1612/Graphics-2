#pragma once

#include "core/GL.h"

namespace Config
{

    constexpr int         kWindowWidth  = 1280;
    constexpr int         kWindowHeight = 720;
    constexpr const char* kWindowTitle  = "The Last Show - Haunted Circus";
    constexpr bool        kVSync        = true;

    constexpr float kMaxDeltaTime = 0.1f;

    constexpr const char* kPlayerModelPath = "assets/models/player/player.obj";
    constexpr float kPlayerMoveSpeed   = 3.0f;
    constexpr float kPlayerSprintMul   = 1.8f;
    constexpr float kPlayerTurnSpeed   = 90.0f;
    constexpr float kPlayerPitchSpeed  = 60.0f;
    constexpr float kPlayerMaxPitch    = 80.0f;
    constexpr float kPlayerEyeHeight   = 1.6f;
    constexpr float kPlayerRadius      = 0.3f;
    constexpr float kPlayerModelHeight = 1.8f;

    constexpr float kFovDeg        = 60.0f;
    constexpr float kNearPlane     = 0.05f;
    constexpr float kFarPlane      = 200.0f;
    constexpr float kFocusMoveTime = 0.8f;

    constexpr float kDefaultTriggerDistance = 2.0f;
    constexpr float kDefaultTriggerAngleDeg = 35.0f;
    constexpr float kDefaultInteractionTime = 3.0f;

    constexpr float kHorrorFadeSpeed = 1.5f;

    constexpr float kFootstepInterval = 0.45f;
}

namespace Keys
{

    constexpr int Forward   = GLFW_KEY_W;
    constexpr int Backward  = GLFW_KEY_S;
    constexpr int Left      = GLFW_KEY_A;
    constexpr int Right     = GLFW_KEY_D;
    constexpr int TurnLeft  = GLFW_KEY_LEFT;
    constexpr int TurnRight = GLFW_KEY_RIGHT;
    constexpr int LookUp    = GLFW_KEY_UP;
    constexpr int LookDown  = GLFW_KEY_DOWN;
    constexpr int Sprint    = GLFW_KEY_LEFT_SHIFT;

    constexpr int Interact = GLFW_KEY_E;

    constexpr int Scene1 = GLFW_KEY_1;
    constexpr int Scene2 = GLFW_KEY_2;

    constexpr int ViewTop         = GLFW_KEY_Z;
    constexpr int ViewFront       = GLFW_KEY_X;
    constexpr int ViewSide        = GLFW_KEY_C;
    constexpr int ViewPerspective = GLFW_KEY_V;

    constexpr int Flashlight    = GLFW_KEY_F;
    constexpr int LightBrighter = GLFW_KEY_EQUAL;
    constexpr int LightDimmer   = GLFW_KEY_MINUS;
    constexpr int LightColor    = GLFW_KEY_B;
    constexpr int LightAuto     = GLFW_KEY_L;
    constexpr int SunToggle     = GLFW_KEY_K;

    constexpr int Horror = GLFW_KEY_H;

    constexpr int ToggleHelp   = GLFW_KEY_F1;
    constexpr int ToggleGizmos = GLFW_KEY_G;
    constexpr int Quit         = GLFW_KEY_ESCAPE;
}
