#include "interaction/Interactable.h"

#include "core/MathUtils.h"
#include "interaction/Animation.h"
#include "scene/SceneObject.h"

#include <cmath>
#include <utility>

Interactable::Interactable(const InteractableSettings& settings, std::unique_ptr<Animation> animation)
    : m_settings(settings), m_animation(std::move(animation))
{
}

Interactable::~Interactable() = default;

bool Interactable::CanTrigger(const glm::vec3& playerPosition, const glm::vec3& playerLookDir,
                              const glm::vec3& objectCenter) const
{
    // TODO(WP2): return true only if BOTH hold:
    //   1) DistanceTo(playerPosition, objectCenter) <= m_settings.triggerDistance
    //   2) MathUtils::AngleBetweenDeg(playerLookDir, objectCenter - playerPosition) <= m_settings.triggerAngleDeg
    //      (decide as a team: compare on the floor plane only (y = 0) so looking up/down
    //       doesn't matter, or in 3D. Floor plane is easier to play.)
    (void)playerPosition;
    (void)playerLookDir;
    (void)objectCenter;
    return false;
}

float Interactable::DistanceTo(const glm::vec3& playerPosition, const glm::vec3& objectCenter) const
{
    return MathUtils::DistanceXZ(playerPosition, objectCenter);
}

CameraPose Interactable::ComputeCameraPose(const glm::vec3& objectCenter) const
{
    // TODO(WP2): place the camera on a sphere around the object using m_settings.camera:
    //   target   = objectCenter + camera.targetOffset
    //   position = target + camera.distance * (cos(pitch) * sin(yaw), sin(pitch), cos(pitch) * cos(yaw))
    //   fovDeg   = camera.fovDeg
    // Tune distance/fov per object so it "occupies most of the camera's view".
    CameraPose pose;
    pose.target = objectCenter + m_settings.camera.targetOffset;
    pose.position = pose.target + glm::vec3(0.0f, 0.0f, m_settings.camera.distance);  // placeholder: straight in front
    pose.fovDeg = m_settings.camera.fovDeg;
    return pose;
}

void Interactable::Start(SceneObject& owner)
{
    m_running = true;
    m_elapsed = 0.0f;
    if (m_animation) m_animation->Start(owner.interactionAnim);
}

void Interactable::Update(float dt, SceneObject& owner)
{
    if (!m_running) return;
    m_elapsed += dt;
    if (m_animation) m_animation->Update(dt, owner.interactionAnim);
}

void Interactable::Reset(SceneObject& owner)
{
    m_running = false;
    m_elapsed = 0.0f;
    if (m_animation) m_animation->Reset(owner.interactionAnim);
    else owner.interactionAnim.Reset();
}
