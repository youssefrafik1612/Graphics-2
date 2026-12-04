#include "interaction/InteractionSystem.h"

#include "camera/CameraController.h"
#include "interaction/Interactable.h"
#include "player/Player.h"
#include "scene/Scene.h"
#include "scene/SceneObject.h"

#include <cmath>

namespace
{
    // Clock for the hover glow (advanced in Update every frame).
    // There is exactly one InteractionSystem, owned by the Application.
    float g_glowClock = 0.0f;

    constexpr float kGlowSpeed = 4.0f;   // radians per second of the pulse
    constexpr float kGlowMin = 0.35f;    // never fully off while hovered, so it reads clearly
}

void InteractionSystem::UpdateHover(const Player& player, Scene& scene)
{
    if (IsBusy()) return;

    // 1) Clear the old highlight.
    if (m_hovered) m_hovered->highlight = 0.0f;

    // 2) What can the player use right now? (distance AND angle, see Interactable::CanTrigger)
    m_hovered = FindBestTarget(player, scene);

    // 3) Pulse it, so the player knows E will work here.
    if (m_hovered)
    {
        const float wave = 0.5f + 0.5f * std::sin(g_glowClock * kGlowSpeed);
        m_hovered->highlight = kGlowMin + (1.0f - kGlowMin) * wave;
    }
}

bool InteractionSystem::TryInteract(const Player& player, Scene& scene, CameraController& camera)
{
    // Already busy: E during the animation ends it early (fly back + reset).
    if (IsBusy())
    {
        if (m_state == State::Playing && m_active && m_active->GetInteractable())
        {
            camera.EndFocus(m_active->GetInteractable()->Settings().cameraMoveTime);
            m_state = State::FlyingOut;
        }
        return false;
    }

    // Spec: pressing E outside an object's distance / angle must do nothing.
    SceneObject* target = FindBestTarget(player, scene);
    if (!target) return false;

    // The glow is only for "you can press E"; switch it off while the object performs.
    if (m_hovered) m_hovered->highlight = 0.0f;
    m_hovered = nullptr;

    m_active = target;
    Interactable& it = *target->GetInteractable();

    // Spec: the camera moves automatically to this object's own position and angle.
    camera.BeginFocus(it.ComputeCameraPose(target->GetWorldCenter()), it.Settings().cameraMoveTime);
    m_state = State::FlyingIn;

    if (onStarted) onStarted(*target);
    return true;
}

void InteractionSystem::Update(float dt, CameraController& camera)
{
    g_glowClock += dt;

    if (m_state == State::Idle) return;

    // Safety: the object vanished (should not happen). Go back to normal navigation.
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
        // Wait until the camera has arrived, then the object starts to respond.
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
        // Keep the motion going while the camera leaves, so nothing freezes mid-air.
        it.Update(dt, *m_active);
        if (!camera.IsFocusActive())
        {
            // Spec: after the interaction the object returns to its initial state.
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
    // Scene switch: stop right now, object back to its initial state, camera home.
    if (m_active && m_active->GetInteractable())
        m_active->GetInteractable()->Reset(*m_active);

    if (m_state != State::Idle)
        camera.EndFocus(0.0f);  // 0 seconds = snap back to normal navigation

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

        // Several in range: the nearest one wins.
        const float d = it->DistanceTo(playerPos, center);
        if (!best || d < bestDistance)
        {
            best = obj;
            bestDistance = d;
        }
    }
    return best;
}
