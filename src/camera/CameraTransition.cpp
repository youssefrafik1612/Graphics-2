#include "camera/CameraTransition.h"

#include "core/MathUtils.h"

void CameraTransition::Start(const CameraPose& from, const CameraPose& to, float seconds)
{
    m_from = from;
    m_to = to;
    m_duration = seconds > 0.0f ? seconds : 0.0f;
    m_elapsed = 0.0f;
    m_active = true;
}

void CameraTransition::Update(float dt)
{
    if (!m_active) return;
    m_elapsed += dt;
    if (m_elapsed > m_duration) m_elapsed = m_duration;
}

float CameraTransition::Progress() const
{
    if (m_duration <= 0.0f) return 1.0f;
    return MathUtils::SmoothStep(m_elapsed / m_duration);
}

CameraPose CameraTransition::Current() const
{
    return Lerp(m_from, m_to, Progress());
}

CameraPose CameraTransition::Lerp(const CameraPose& a, const CameraPose& b, float t)
{
    CameraPose r;
    r.position = glm::mix(a.position, b.position, t);
    r.target   = glm::mix(a.target, b.target, t);
    const glm::vec3 up = glm::mix(a.up, b.up, t);
    r.up       = glm::length(up) > 1e-4f ? glm::normalize(up) : b.up;
    r.fovDeg   = MathUtils::Lerp(a.fovDeg, b.fovDeg, t);
    return r;
}
