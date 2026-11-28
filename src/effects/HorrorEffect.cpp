#include "effects/HorrorEffect.h"

#include "core/Config.h"
#include "core/MathUtils.h"
#include "render/Shader.h"
#include "scene/Scene.h"

void HorrorEffect::Update(float dt)
{
    m_time += dt;
    m_amount = MathUtils::MoveTowards(m_amount, m_active ? 1.0f : 0.0f, Config::kHorrorFadeSpeed * dt);
}

glm::vec3 HorrorEffect::GetCameraShakeOffset() const
{
    // TODO(WP3): camera shake, scaled by m_amount. Smooth noise looks better than rand():
    //   x = MathUtils::Noise1D(m_time * shakeSpeed)        * shakeStrength * m_amount
    //   y = MathUtils::Noise1D(m_time * shakeSpeed + 17.0f) * shakeStrength * m_amount
    //   (add an occasional stronger "jolt", timed with a clown laugh sound, for a scare)
    return glm::vec3(0.0f);
}

float HorrorEffect::GetCameraRollDeg() const
{
    // TODO(WP3): slow uneasy tilt, e.g. Noise1D(m_time * 0.7f) * rollStrength * m_amount
    return 0.0f;
}

LightEffectParams HorrorEffect::GetLightEffects() const
{
    // TODO(WP3): lights dim and move creepily, scaled by m_amount:
    //   p.dim = mix(1, lightDim, m_amount); p.flicker = flicker * m_amount;
    //   p.sway = sway * m_amount; p.tint = mix(vec3(1), vec3(1, 0.45, 0.45), m_amount)
    //   (circus look: string lights turn blood red and stutter, the stage
    //    spotlight swings around like a searchlight)
    // (LightManager::Update applies these.)
    LightEffectParams p;
    return p;
}

void HorrorEffect::ApplyToObjects(Scene& scene, float dt)
{
    // TODO(WP3): objects animate slowly ON THEIR OWN (no interaction) while m_amount > 0.
    //   Find objects by name with scene.FindObject("...") and write obj->horrorAnim.
    //   Circus ideas (names as in BigTopScene / BackstageScene):
    //     "Balloons"        drift upward and sway:  offset.y = 1.5 * m_amount, rotationDeg.z = sin(t) * 8
    //     "Circus ball"     creeps across the ring by itself: offset.x = sin(t * creepSpeed) * 1.5
    //     "Clown statue"    slowly turns to follow the player (rotationDeg.y)
    //     "Cage wagon"      rocks: rotationDeg.z = sin(t * 2) * 3
    //     "Jester doll"     tilts its head: rotationDeg.z = sin(t * 0.8) * 15
    //     "Clown mannequin" leans toward the player; "Costume rack" sways
    //     "Vanity mirror"   tint pulses blood red
    //   Skip the ground / walls (countsAsImportedModel == false) and the object being
    //   interacted with. Multiply everything by m_amount: it then fades back to the reset state by itself.
    (void)scene;
    (void)dt;
}

void HorrorEffect::ApplyToShader(const Shader& shader) const
{
    shader.setFloat("horrorAmount", m_amount);
    shader.setFloat("time", m_time);
    // TODO(WP3, optional): thicker fog while horror is on, e.g.
    //   shader.setFloat("fogDensity", baseDensity + 0.08f * m_amount);
}

void HorrorEffect::ResetObjects(Scene& scene)
{
    for (auto& obj : scene.Objects())
        obj->horrorAnim.Reset();
}
