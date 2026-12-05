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
    // Spec: E works only inside BOTH the object's distance AND its viewing angle.
    // Team decision: everything is measured on the floor plane (y ignored), so the
    // player does not have to look exactly up or down at small / tall objects.

    // 1) Distance
    const float distance = DistanceTo(playerPosition, objectCenter);
    if (distance > m_settings.triggerDistance) return false;

    // Standing (almost) on the centre: any view direction counts as "looking at it".
    if (distance < 0.05f) return true;

    // 2) Viewing angle between where the player looks and where the object is
    const glm::vec3 lookFlat(playerLookDir.x, 0.0f, playerLookDir.z);
    const glm::vec3 toObjectFlat(objectCenter.x - playerPosition.x, 0.0f,
                                 objectCenter.z - playerPosition.z);

    // Looking straight up / down has no floor direction: do not trigger.
    if (glm::length(lookFlat) < 1e-4f) return false;

    const float angle = MathUtils::AngleBetweenDeg(lookFlat, toObjectFlat);
    return angle <= m_settings.triggerAngleDeg;
}

float Interactable::DistanceTo(const glm::vec3& playerPosition, const glm::vec3& objectCenter) const
{
    return MathUtils::DistanceXZ(playerPosition, objectCenter);
}

CameraPose Interactable::ComputeCameraPose(const glm::vec3& objectCenter) const
{
    // Camera on a sphere around the object (world axes, same values WP4 tuned):
    //   yaw 0 = on the +Z side, yaw 90 = on the +X side, pitch > 0 = above looking down.
    const InteractionCamera& cam = m_settings.camera;

    // Keep away from straight up / down so lookAt never flips.
    const float pitch = glm::radians(glm::clamp(cam.pitchDeg, -85.0f, 85.0f));
    const float yaw = glm::radians(cam.yawDeg);
    const float distance = cam.distance > 0.1f ? cam.distance : 0.1f;

    const glm::vec3 direction(std::cos(pitch) * std::sin(yaw),
                              std::sin(pitch),
                              std::cos(pitch) * std::cos(yaw));

    CameraPose pose;
    pose.target = objectCenter + cam.targetOffset;
    pose.position = pose.target + direction * distance;
    pose.up = glm::vec3(0.0f, 1.0f, 0.0f);
    pose.fovDeg = glm::clamp(cam.fovDeg, 10.0f, 90.0f);
    return pose;
}

void Interactable::Start(SceneObject& owner)
{
    m_running = true;
    m_elapsed = 0.0f;
    if (m_animation) m_animation->Start(owner.interactionAnim);
    for (Linked& l : m_linked) l.animation->Start(l.object->interactionAnim);
}

void Interactable::Update(float dt, SceneObject& owner)
{
    if (!m_running) return;
    m_elapsed += dt;
    if (m_animation) m_animation->Update(dt, owner.interactionAnim);
    for (Linked& l : m_linked) l.animation->Update(dt, l.object->interactionAnim);
}

void Interactable::Reset(SceneObject& owner)
{
    m_running = false;
    m_elapsed = 0.0f;
    if (m_animation) m_animation->Reset(owner.interactionAnim);
    else owner.interactionAnim.Reset();
    for (Linked& l : m_linked) l.animation->Reset(l.object->interactionAnim);  // spec: initial state
}

void Interactable::CollectTypes(std::vector<int>& out) const
{
    std::vector<AnimationType> types;
    if (m_animation) m_animation->CollectTypes(types);
    for (const Linked& l : m_linked) l.animation->CollectTypes(types);
    for (AnimationType t : types) out.push_back(static_cast<int>(t));
}

void Interactable::AddLinked(SceneObject& object, std::unique_ptr<Animation> animation)
{
    if (!animation) return;
    Linked l;
    l.object = &object;
    l.animation = std::move(animation);
    m_linked.push_back(std::move(l));
}
