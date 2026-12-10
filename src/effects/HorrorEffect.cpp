#include "effects/HorrorEffect.h"

#include "core/Config.h"
#include "core/MathUtils.h"
#include "render/Shader.h"
#include "scene/Scene.h"
#include <cmath>
#include "interaction/Interactable.h"

void HorrorEffect::Update(float dt)
{
    m_time += dt;
    m_amount = MathUtils::MoveTowards(m_amount, m_active ? 1.0f : 0.0f, Config::kHorrorFadeSpeed * dt);
}

glm::vec3 HorrorEffect::GetCameraShakeOffset() const
{
    float x = MathUtils::Noise1D(m_time * shakeSpeed) * shakeStrength * m_amount;
    float y = MathUtils::Noise1D(m_time * shakeSpeed + 17.0f) * shakeStrength * m_amount;

    float jolt = MathUtils::Noise1D(m_time * 1.5f);

    if (jolt > 0.8f)
    {
        x *= 6.0f;
        y *= 6.0f;
    }

    return glm::vec3(x, y, 0.0f);
}

float HorrorEffect::GetCameraRollDeg() const
{
    float roll = MathUtils::Noise1D(m_time * 0.7f) * rollStrength * m_amount;
    return roll;
}

LightEffectParams HorrorEffect::GetLightEffects() const
{
    LightEffectParams p;
    p.dim = MathUtils::Lerp(1.0f, lightDim, m_amount);
    p.flicker = flicker * m_amount;
    p.sway = sway * m_amount;
    p.tint = glm::mix(glm::vec3(1.0f), glm::vec3(1.0f, 0.45f, 0.45f), m_amount);
    return p;
}

void HorrorEffect::ApplyToObjects(Scene& scene, float dt)
{
    ResetObjects(scene);
    SceneObject* balloons = scene.FindObject("Balloons");
    if (balloons != nullptr && (!balloons->IsInteractable() || !balloons->GetInteractable()->IsRunning()))
    {
        balloons->horrorAnim.offset.y = 1.5f * m_amount;
        balloons->horrorAnim.rotationDeg.z = std::sin(m_time) * 8.0f * m_amount;
    }

    SceneObject* ball = scene.FindObject("Circus ball");
    if (ball != nullptr && (!ball->IsInteractable() || !ball->GetInteractable()->IsRunning()))
    {
        ball->horrorAnim.offset.x = std::sin(m_time * creepSpeed) * 1.5f * m_amount;
    }

    SceneObject* cage = scene.FindObject("Cage wagon");
    if (cage != nullptr && (!cage->IsInteractable() || !cage->GetInteractable()->IsRunning()))
    {
        cage->horrorAnim.rotationDeg.z = std::sin(m_time * 2.0f) * 3.0f * m_amount;
    }

    SceneObject* jester = scene.FindObject("Jester doll");
    if (jester != nullptr && (!jester->IsInteractable() || !jester->GetInteractable()->IsRunning()))
    {
        jester->horrorAnim.rotationDeg.z = std::sin(m_time * 0.8f) * 15.0f * m_amount;
    }

    SceneObject* mannequin = scene.FindObject("Clown mannequin");
    if (mannequin != nullptr && (!mannequin->IsInteractable() || !mannequin->GetInteractable()->IsRunning()))
    {
        mannequin->horrorAnim.rotationDeg.x = std::sin(m_time * 0.6f) * 10.0f * m_amount;
    }

    SceneObject* rack = scene.FindObject("Costume rack");
    if (rack != nullptr && (!rack->IsInteractable() || !rack->GetInteractable()->IsRunning()))
    {
        rack->horrorAnim.rotationDeg.z = std::sin(m_time * 0.7f) * 5.0f * m_amount;
    }

    SceneObject* mirror = scene.FindObject("Vanity mirror");
    if (mirror != nullptr && (!mirror->IsInteractable() || !mirror->GetInteractable()->IsRunning()))
    {
        float pulse = (0.5f + 0.5f * std::sin(m_time * 2.0f)) * m_amount;
        mirror->horrorAnim.tint = glm::mix(glm::vec4(1.0f), glm::vec4(1.0f, 0.2f, 0.2f, 1.0f), pulse);
    }

    SceneObject* clown = scene.FindObject("Clown statue");
    if (clown != nullptr && (!clown->IsInteractable() || !clown->GetInteractable()->IsRunning()))
    {
        clown->horrorAnim.rotationDeg.y = std::sin(m_time * creepSpeed) * 30.0f * m_amount;
    }

    (void)dt;
}

void HorrorEffect::ApplyToShader(const Shader& shader) const
{
    shader.setFloat("horrorAmount", m_amount);
    shader.setFloat("time", m_time);
}

void HorrorEffect::ResetObjects(Scene& scene)
{
    for (auto& obj : scene.Objects())
        obj->horrorAnim.Reset();
}
