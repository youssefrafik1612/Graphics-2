#pragma once

#include "core/Config.h"
#include "scene/SceneObject.h"

#include <glm/glm.hpp>

class Input;
class Model;
class Scene;
class Shader;

class Player
{
public:
    Player();

    void SetModel(Model* model);

    void Spawn(const glm::vec3& position, float yawDeg);

    void Update(const Input& input, float dt, const Scene& scene);

    void Draw(const Shader& shader) const;

    glm::vec3 GetPosition() const { return m_position; }
    glm::vec3 GetEyePosition() const;
    float     GetYaw() const   { return m_yawDeg; }
    float     GetPitch() const { return m_pitchDeg; }
    glm::vec3 GetForward() const;
    glm::vec3 GetRight() const;
    glm::vec3 GetLookDirection() const;
    bool      IsMoving() const { return m_isMoving; }
    bool      HitBoundaryThisFrame() const { return m_hitBoundary; }

    SceneObject&       Body()       { return m_body; }
    const SceneObject& Body() const { return m_body; }

    float moveSpeed         = Config::kPlayerMoveSpeed;
    float sprintMultiplier  = Config::kPlayerSprintMul;
    float turnSpeedDeg      = Config::kPlayerTurnSpeed;
    float pitchSpeedDeg     = Config::kPlayerPitchSpeed;
    float maxPitchDeg       = Config::kPlayerMaxPitch;
    float eyeHeight         = Config::kPlayerEyeHeight;
    float radius            = Config::kPlayerRadius;
    float modelYawOffsetDeg = 0.0f;
    bool  visible           = true;

private:
    void SyncBody();

    glm::vec3   m_position{0.0f};
    float       m_yawDeg = -90.0f;
    float       m_pitchDeg = 0.0f;
    bool        m_isMoving = false;
    bool        m_hitBoundary = false;
    SceneObject m_body;
};
