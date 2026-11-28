#include "player/Player.h"

#include "core/Input.h"
#include "core/MathUtils.h"
#include "render/Model.h"
#include "scene/Scene.h"

Player::Player()
    : m_body("Player", nullptr)
{
    m_body.countsAsImportedModel = false;  // the player is not one of a scene's 8 models
}

void Player::SetModel(Model* model)
{
    m_body.model = model;
    m_body.FitToHeight(Config::kPlayerModelHeight);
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

    // ---- TEMP basic controls so the whole team can walk around from day one ----
    // Turning (arrow keys).
    m_yawDeg   += input.Axis(Keys::TurnRight, Keys::TurnLeft) * turnSpeedDeg * dt;
    m_pitchDeg += input.Axis(Keys::LookUp, Keys::LookDown) * pitchSpeedDeg * dt;
    m_pitchDeg  = glm::clamp(m_pitchDeg, -maxPitchDeg, maxPitchDeg);

    // Moving (W/A/S/D), time-based: speed * dt.
    glm::vec3 move = GetForward() * input.Axis(Keys::Forward, Keys::Backward)
                   + GetRight()   * input.Axis(Keys::Right, Keys::Left);
    m_isMoving = glm::length(move) > 0.0f;
    if (m_isMoving)
        m_position += glm::normalize(move) * moveSpeed * dt;

    // TODO(WP1): finish the movement rules:
    //  1) boundaries (spec): keep the player inside scene.GetBounds() using
    //     Bounds::Clamp(m_position, radius); set m_hitBoundary = true when it had to clamp.
    //  2) don't walk through solid furniture: if scene.CollidesWithObjects(newPos, radius),
    //     cancel (or slide along) that part of the move.
    //  3) Keys::Sprint multiplies the speed by sprintMultiplier.
    //  4) optional polish: smooth acceleration, head bob while walking.
    (void)scene;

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
    // Models usually face +Z. Turning +Z into our forward (cos yaw, 0, sin yaw)
    // needs a Y rotation of (90 - yaw) degrees.
    m_body.transform.position = m_position;
    m_body.transform.rotationDeg.y = 90.0f - m_yawDeg + modelYawOffsetDeg;
}
