#include "interaction/InteractionSystem.h"

#include "camera/CameraController.h"
#include "interaction/Interactable.h"
#include "player/Player.h"
#include "scene/Scene.h"
#include "scene/SceneObject.h"

void InteractionSystem::UpdateHover(const Player& player, Scene& scene)
{
    // TODO(WP2): when Idle:
    //   1) set highlight = 0 on the previously hovered object
    //   2) m_hovered = FindBestTarget(player, scene)
    //   3) give m_hovered a visible highlight (e.g. 0.5 + 0.5*sin(time)) so the
    //      player knows E will work. GetPrompt() then shows its prompt text.
    (void)player;
    (void)scene;
}

bool InteractionSystem::TryInteract(const Player& player, Scene& scene, CameraController& camera)
{
    // TODO(WP2):
    //   if busy -> (optional) let E end the current interaction early, return false
    //   target = FindBestTarget(player, scene); if none -> return false (spec: no action out of range)
    //   m_active = target; Interactable& it = *target->GetInteractable();
    //   camera.BeginFocus(it.ComputeCameraPose(target->GetWorldCenter()), it.Settings().cameraMoveTime);
    //   m_state = State::FlyingIn; if (onStarted) onStarted(*target); return true;
    (void)player;
    (void)scene;
    (void)camera;
    return false;
}

void InteractionSystem::Update(float dt, CameraController& camera)
{
    // TODO(WP2): the state machine:
    //   FlyingIn : wait until !camera.IsMoving() -> m_active->GetInteractable()->Start(*m_active); m_state = Playing
    //   Playing  : interactable->Update(dt, *m_active); when interactable->IsFinished()
    //              -> camera.EndFocus(cameraMoveTime); m_state = FlyingOut
    //   FlyingOut: when !camera.IsFocusActive() -> interactable->Reset(*m_active) (spec: initial state)
    //              -> if (onFinished) onFinished(*m_active); m_active = nullptr; m_state = Idle
    (void)dt;
    (void)camera;
}

void InteractionSystem::Cancel(CameraController& camera)
{
    // TODO(WP2): if an interaction is active: reset the object (Interactable::Reset),
    //   camera.EndFocus(0.0f) to snap back, clear highlight, m_active = nullptr, m_state = Idle.
    (void)camera;
    if (m_hovered) m_hovered->highlight = 0.0f;
    m_hovered = nullptr;
}

std::string InteractionSystem::GetPrompt() const
{
    if (IsBusy() || !m_hovered || !m_hovered->GetInteractable()) return "";
    return m_hovered->GetInteractable()->Settings().prompt;
}

SceneObject* InteractionSystem::FindBestTarget(const Player& player, Scene& scene) const
{
    // TODO(WP2): loop over scene.GetInteractables(); keep the objects whose
    //   GetInteractable()->CanTrigger(player.GetPosition(), player.GetLookDirection(), obj->GetWorldCenter())
    //   is true, and return the nearest one (Interactable::DistanceTo). nullptr if none.
    (void)player;
    (void)scene;
    return nullptr;
}
