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

    const float distance = DistanceTo(playerPosition, objectCenter);
    if (distance > m_settings.triggerDistance) return false;

    if (distance < 0.05f) return true;

    const glm::vec3 lookFlat(playerLookDir.x, 0.0f, playerLookDir.z);
    const glm::vec3 toObjectFlat(objectCenter.x - playerPosition.x, 0.0f,
                                 objectCenter.z - playerPosition.z);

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

    const InteractionCamera& cam = m_settings.camera;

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
    for (Linked& l : m_linked) l.animation->Reset(l.object->interactionAnim);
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
