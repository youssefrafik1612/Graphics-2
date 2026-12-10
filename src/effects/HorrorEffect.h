#pragma once

#include "lighting/Lights.h"

#include <glm/glm.hpp>

class Scene;
class Shader;

class HorrorEffect
{
public:
    void  Toggle()              { m_active = !m_active; }
    void  SetActive(bool on)    { m_active = on; }
    bool  IsActive() const      { return m_active; }
    float Amount() const        { return m_amount; }

    void Update(float dt);

    glm::vec3 GetCameraShakeOffset() const;
    float     GetCameraRollDeg() const;

    LightEffectParams GetLightEffects() const;

    void ApplyToObjects(Scene& scene, float dt);

    void ApplyToShader(const Shader& shader) const;

    void ResetObjects(Scene& scene);

    float shakeStrength = 0.05f;
    float shakeSpeed    = 14.0f;
    float rollStrength  = 2.0f;
    float lightDim      = 0.8f;
    float flicker       = 0.55f;
    float sway          = 0.5f;
    float creepSpeed    = 0.4f;

private:
    bool  m_active = false;
    float m_amount = 0.0f;
    float m_time = 0.0f;
};
