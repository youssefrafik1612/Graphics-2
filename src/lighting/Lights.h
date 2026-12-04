#pragma once
// =====================================================================
//  Lights.h  -  C++ mirrors of the GLSL light structs in shaders/scene.frag.
//  You set colour + intensity here; LightManager::Upload converts them
//  into the lab's ambient / diffuse / specular terms.
//  Spec: at least 3 light sources, each of a different type.
//  Owner: WP3 (Lighting & Horror)
// =====================================================================
#include <glm/glm.hpp>

// Sun / moon: lights the whole scene from one direction.
struct DirectionalLight
{
    glm::vec3 direction{-0.3f, -1.0f, -0.2f};  // the way the light TRAVELS (towards the ground)
    glm::vec3 color{0.55f, 0.6f, 0.8f};        // cold moonlight
    float     intensity = 0.5f;
    float     ambient = 0.25f;                 // fraction of colour added everywhere
    float     specular = 0.3f;
    bool      enabled = true;
};

// Lamp / candle / fire: lights the area around a position, fades with distance.
struct PointLight
{
    glm::vec3 position{0.0f, 2.5f, 0.0f};
    glm::vec3 color{1.0f, 0.75f, 0.45f};       // warm bulb
    float     intensity = 1.0f;
    float     ambient = 0.05f;
    float     specular = 0.6f;
    float     constant = 1.0f;                 // attenuation (learnopengl table: ~50 m range)
    float     linear = 0.09f;
    float     quadratic = 0.032f;
    bool      enabled = true;
    bool      showGizmo = true;
    bool      flicker = false;                // draw a small cube where the light is
};

// Flashlight / stage light: a cone.
struct SpotLight
{
    glm::vec3 position{0.0f, 2.0f, 0.0f};
    glm::vec3 direction{0.0f, -1.0f, 0.0f};
    glm::vec3 color{1.0f, 0.95f, 0.85f};
    float     intensity = 1.5f;
    float     cutOffDeg = 12.5f;               // full brightness inside this angle
    float     outerCutOffDeg = 18.0f;          // fades to zero at this angle
    float     ambient = 0.0f;
    float     specular = 1.0f;
    float     constant = 1.0f;
    float     linear = 0.09f;
    float     quadratic = 0.032f;
    bool      enabled = true;
    bool      attachToPlayer = false;          // true = flashlight: follows the player's eyes
    bool      showGizmo = true;
};

// Written by HorrorEffect every frame, applied by LightManager::Update.
struct LightEffectParams
{
    float     dim = 1.0f;       // brightness multiplier (1 = normal)
    float     flicker = 0.0f;   // 0..1 random flicker strength
    float     sway = 0.0f;      // 0..1 how much the lights swing / wobble
    glm::vec3 tint{1.0f};       // colour multiplier (e.g. towards red)
};
