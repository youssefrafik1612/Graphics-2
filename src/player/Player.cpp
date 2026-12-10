#include "player/Player.h"

#include "core/Input.h"
#include "core/MathUtils.h"
#include "render/Model.h"
#include "scene/Scene.h"

Player::Player()
    : m_body("Player", nullptr)
{
    m_body.countsAsImportedModel = false;
}

void Player::SetModel(Model* model)
{
    m_body.model = model;
    m_body.FitToHeight(Config::kPlayerModelHeight);
    if (model && model->IsFallback())
    {

        m_body.transform.scale = glm::vec3(0.5f, Config::kPlayerModelHeight, 0.3f);
        m_body.CenterOnFloor();
    }
    SyncBody();
}

void Player::Spawn(const glm::vec3& position, float yawDeg)
{
    m_position = position;
    m_yawDeg = yawDeg;
    m_pitchDeg = 0.0f;
    m_isMoving = false;
    m_hitBoundary = false;
    SyncBody();
}

void Player::Update(const Input& input, float dt, const Scene& scene)
{
    m_hitBoundary = false;

    m_yawDeg   += input.Axis(Keys::TurnRight, Keys::TurnLeft) * turnSpeedDeg * dt;
    m_pitchDeg += input.Axis(Keys::LookUp, Keys::LookDown) * pitchSpeedDeg * dt;
    m_pitchDeg  = glm::clamp(m_pitchDeg, -maxPitchDeg, maxPitchDeg);
    if (m_yawDeg > 360.0f)  m_yawDeg -= 360.0f;
    if (m_yawDeg < -360.0f) m_yawDeg += 360.0f;

    glm::vec3 move = GetForward() * input.Axis(Keys::Forward, Keys::Backward)
                   + GetRight()   * input.Axis(Keys::Right, Keys::Left);
    m_isMoving = glm::length(move) > 0.0f;
    if (m_isMoving)
    {
        const float speed = moveSpeed * (input.IsDown(Keys::Sprint) ? sprintMultiplier : 1.0f);
        const glm::vec3 step = glm::normalize(move) * speed * dt;

        const bool stuck = scene.CollidesWithObjects(m_position, radius);
        glm::vec3 tryX = m_position + glm::vec3(step.x, 0.0f, 0.0f);
        if (stuck || !scene.CollidesWithObjects(tryX, radius)) m_position = tryX;
        glm::vec3 tryZ = m_position + glm::vec3(0.0f, 0.0f, step.z);
        if (stuck || !scene.CollidesWithObjects(tryZ, radius)) m_position = tryZ;
    }

    const glm::vec3 clamped = scene.GetBounds().Clamp(m_position, radius);
    if (clamped.x != m_position.x || clamped.z != m_position.z)
    {
        m_hitBoundary = true;
        m_position = clamped;
    }

    SyncBody();
}

void Player::Draw(const Shader& shader) const
{
    if (visible) m_body.Draw(shader);
}

glm::vec3 Player::GetEyePosition() const
{
    return m_position + glm::vec3(0.0f, eyeHeight, 0.0f);
}

glm::vec3 Player::GetForward() const
{
    return MathUtils::DirectionFromYawPitch(m_yawDeg, 0.0f);
}

glm::vec3 Player::GetRight() const
{
    return glm::normalize(glm::cross(GetForward(), glm::vec3(0.0f, 1.0f, 0.0f)));
}

glm::vec3 Player::GetLookDirection() const
{
    return MathUtils::DirectionFromYawPitch(m_yawDeg, m_pitchDeg);
}

void Player::SyncBody()
{

    m_body.transform.position = m_position;
    m_body.transform.rotationDeg.y = 90.0f - m_yawDeg + modelYawOffsetDeg;
}
