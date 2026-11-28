#pragma once
// =====================================================================
//  HorrorEffect.h  -  one key (Keys::Horror) toggles it, any scene, any time.
//  Spec: it must show ALL of:
//    1) camera movement           -> GetCameraShakeOffset / GetCameraRollDeg
//    2) light effects & animation -> GetLightEffects (dim, flicker, sway, tint)
//    3) objects animating on their own, without interaction -> ApplyToObjects
//  Use Amount() (fades 0..1) for visuals so it eases in and out.
//  Owner: WP3 (Lighting & Horror)
// =====================================================================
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
    float Amount() const        { return m_amount; }  // 0 = off ... 1 = full horror

    // Fades Amount toward 0 / 1 and advances the internal clock.
    void Update(float dt);

    // 1) camera movement (CameraController::SetShake)
    glm::vec3 GetCameraShakeOffset() const;
    float     GetCameraRollDeg() const;

    // 2) lights (LightManager::SetEffectParams)
    LightEffectParams GetLightEffects() const;

    // 3) objects animate slowly on their own: writes SceneObject::horrorAnim.
    //    Must leave every horrorAnim at its reset value once Amount() is back to 0.
    void ApplyToObjects(Scene& scene, float dt);

    // Extra shader uniforms (horrorAmount, time; WP3 may add fog / vignette...).
    void ApplyToShader(const Shader& shader) const;

    // Clears every object's horror layer (scene switch).
    void ResetObjects(Scene& scene);

    // ---- tunables ----
    float shakeStrength = 0.05f;  // metres
    float shakeSpeed    = 14.0f;  // noise frequency
    float rollStrength  = 2.0f;   // degrees
    float lightDim      = 0.35f;  // light multiplier at full horror
    float flicker       = 0.7f;   // 0..1
    float sway          = 0.5f;   // 0..1
    float creepSpeed    = 0.4f;   // object animation speed

private:
    bool  m_active = false;
    float m_amount = 0.0f;
    float m_time = 0.0f;
};
