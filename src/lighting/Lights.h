#pragma once

#include <glm/glm.hpp>

struct DirectionalLight
{
    glm::vec3 direction{-0.3f, -1.0f, -0.2f};
    glm::vec3 color{0.55f, 0.6f, 0.8f};
    float     intensity = 0.5f;
    float     ambient = 0.25f;
    float     specular = 0.3f;
    bool      enabled = true;
};

struct PointLight
{
    glm::vec3 position{0.0f, 2.5f, 0.0f};
    glm::vec3 color{1.0f, 0.75f, 0.45f};
    float     intensity = 1.0f;
    float     ambient = 0.05f;
    float     specular = 0.6f;
    float     constant = 1.0f;
    float     linear = 0.09f;
    float     quadratic = 0.032f;
    bool      enabled = true;
    bool      showGizmo = true;
    bool      flicker = false;
};

struct SpotLight
{
    glm::vec3 position{0.0f, 2.0f, 0.0f};
    glm::vec3 direction{0.0f, -1.0f, 0.0f};
    glm::vec3 color{1.0f, 0.95f, 0.85f};
    float     intensity = 1.5f;
    float     cutOffDeg = 12.5f;
    float     outerCutOffDeg = 18.0f;
    float     ambient = 0.0f;
    float     specular = 1.0f;
    float     constant = 1.0f;
    float     linear = 0.09f;
    float     quadratic = 0.032f;
    bool      enabled = true;
    bool      attachToPlayer = false;
    bool      showGizmo = true;
};

struct LightEffectParams
{
    float     dim = 1.0f;
    float     flicker = 0.0f;
    float     sway = 0.0f;
    glm::vec3 tint{1.0f};
};
