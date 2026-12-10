#include "interaction/InteractionSystem.h"

#include "camera/CameraController.h"
#include "interaction/Interactable.h"
#include "player/Player.h"
#include "scene/Scene.h"
#include "scene/SceneObject.h"

#include <cmath>

namespace
{

    float g_glowClock = 0.0f;

    constexpr float kGlowSpeed = 4.0f;
    constexpr float kGlowMin = 0.35f;
}

void InteractionSystem::UpdateHover(const Player& player, Scene& scene)
{
    if (IsBusy()) return;

    if (m_hovered) m_hovered->highlight = 0.0f;

    m_hovered = FindBestTarget(player, scene);

    if (m_hovered)
    {
        const float wave = 0.5f + 0.5f * std::sin(g_glowClock * kGlowSpeed);
        m_hovered->highlight = kGlowMin + (1.0f - kGlowMin) * wave;
    }
}

bool InteractionSystem::TryInteract(const Player& player, Scene& scene, CameraController& camera)
{

    if (IsBusy())
    {
        if (m_state == State::Playing && m_active && m_active->GetInteractable())
        {
            camera.EndFocus(m_active->GetInteractable()->Settings().cameraMoveTime);
            m_state = State::FlyingOut;
        }
        return false;
    }

    SceneObject* target = FindBestTarget(player, scene);
    if (!target) return false;

    if (m_hovered) m_hovered->highlight = 0.0f;
    m_hovered = nullptr;

    m_active = target;
    Interactable& it = *target->GetInteractable();

    camera.BeginFocus(it.ComputeCameraPose(target->GetWorldCenter()), it.Settings().cameraMoveTime);
    m_state = State::FlyingIn;

    if (onStarted) onStarted(*target);
    return true;
}

void InteractionSystem::Update(float dt, CameraController& camera)
{
    g_glowClock += dt;

    if (m_state == State::Idle) return;

    if (!m_active || !m_active->GetInteractable())
    {
        camera.EndFocus(0.0f);
        m_active = nullptr;
        m_state = State::Idle;
        return;
    }

    Interactable& it = *m_active->GetInteractable();

    switch (m_state)
    {
    case State::FlyingIn:

        if (!camera.IsMoving())
        {
            it.Start(*m_active);
            m_state = State::Playing;
        }
        break;

    case State::Playing:
        it.Update(dt, *m_active);
        if (it.IsFinished())
        {
            camera.EndFocus(it.Settings().cameraMoveTime);
            m_state = State::FlyingOut;
        }
        break;

    case State::FlyingOut:

        it.Update(dt, *m_active);
        if (!camera.IsFocusActive())
        {

            it.Reset(*m_active);
            SceneObject* finished = m_active;
            m_active = nullptr;
            m_state = State::Idle;
            if (onFinished) onFinished(*finished);
        }
        break;

    case State::Idle:
        break;
    }
}

void InteractionSystem::Cancel(CameraController& camera)
{

    if (m_active && m_active->GetInteractable())
        m_active->GetInteractable()->Reset(*m_active);

    if (m_state != State::Idle)
        camera.EndFocus(0.0f);

    if (m_hovered) m_hovered->highlight = 0.0f;
    m_hovered = nullptr;
    m_active = nullptr;
    m_state = State::Idle;
}

std::string InteractionSystem::GetPrompt() const
{
    if (IsBusy() || !m_hovered || !m_hovered->GetInteractable()) return "";
    return m_hovered->GetInteractable()->Settings().prompt;
}

SceneObject* InteractionSystem::FindBestTarget(const Player& player, Scene& scene) const
{
    const glm::vec3 playerPos = player.GetPosition();
    const glm::vec3 lookDir = player.GetLookDirection();

    SceneObject* best = nullptr;
    float bestDistance = 0.0f;

    for (SceneObject* obj : scene.GetInteractables())
    {
        if (!obj) continue;
        Interactable* it = obj->GetInteractable();
        if (!it) continue;

        const glm::vec3 center = obj->GetWorldCenter();
        if (!it->CanTrigger(playerPos, lookDir, center)) continue;

        const float d = it->DistanceTo(playerPos, center);
        if (!best || d < bestDistance)
        {
            best = obj;
            bestDistance = d;
        }
    }
    return best;
}
