#pragma once
// =====================================================================
//  Player.h  -  the character the player controls.
//  Spec: a model for the player is required; the camera is attached to
//  it (first person = its eyes, third person = over its shoulder);
//  movement is keyboard-only and time-based; boundaries are respected.
//  Owner: WP1 (Player, Camera & Core)
// =====================================================================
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

    // Uses `model` as the body and scales it to Config::kPlayerModelHeight.
    void SetModel(Model* model);

    // Teleport (scene switch / spawn). yawDeg uses the MathUtils convention (-90 = facing -Z).
    void Spawn(const glm::vec3& position, float yawDeg);

    // WP1: W/A/S/D movement (time-based), arrow-key turning, boundaries, collisions.
    void Update(const Input& input, float dt, const Scene& scene);

    // Draws the body (the Renderer skips this in first person).
    void Draw(const Shader& shader) const;

    // ---- state ----
    glm::vec3 GetPosition() const { return m_position; }  // feet, on the floor
    glm::vec3 GetEyePosition() const;                      // where the first-person camera sits
    float     GetYaw() const   { return m_yawDeg; }
    float     GetPitch() const { return m_pitchDeg; }
    glm::vec3 GetForward() const;        // facing direction on the floor plane (unit, y = 0)
    glm::vec3 GetRight() const;          // unit, y = 0
    glm::vec3 GetLookDirection() const;  // forward including pitch (unit)
    bool      IsMoving() const { return m_isMoving; }
    bool      HitBoundaryThisFrame() const { return m_hitBoundary; }  // for the "hit a wall" sound

    SceneObject&       Body()       { return m_body; }  // tint it, swap textures...
    const SceneObject& Body() const { return m_body; }

    // ---- tunables ----
    float moveSpeed         = Config::kPlayerMoveSpeed;
    float sprintMultiplier  = Config::kPlayerSprintMul;
    float turnSpeedDeg      = Config::kPlayerTurnSpeed;
    float pitchSpeedDeg     = Config::kPlayerPitchSpeed;
    float maxPitchDeg       = Config::kPlayerMaxPitch;
    float eyeHeight         = Config::kPlayerEyeHeight;
    float radius            = Config::kPlayerRadius;
    float modelYawOffsetDeg = 0.0f;   // if the model faces the wrong way try 90 / 180 / -90
    bool  visible           = true;

private:
    void SyncBody();  // copies position / yaw into the body's transform

    glm::vec3   m_position{0.0f};
    float       m_yawDeg = -90.0f;
    float       m_pitchDeg = 0.0f;
    bool        m_isMoving = false;
    bool        m_hitBoundary = false;
    SceneObject m_body;
};
