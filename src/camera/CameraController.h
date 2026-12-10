#pragma once

#include "camera/CameraTransition.h"
#include "camera/CameraTypes.h"
#include "core/Config.h"
#include "scene/Bounds.h"

#include <glm/glm.hpp>

class Player;

class CameraController
{
public:

    void Update(const Player& player, const Bounds& bounds, float dt, float aspect);

    void PressViewButton(ViewMode planarView);

    void PressPerspectiveButton();
    void SetViewMode(ViewMode mode);

    ViewMode GetViewMode() const   { return m_mode; }
    bool     IsFirstPerson() const { return m_mode == ViewMode::FirstPerson && !IsFocusActive(); }
    bool     IsOrthographic() const { return m_ortho; }

    const glm::mat4& GetView() const       { return m_view; }
    const glm::mat4& GetProjection() const { return m_projection; }
    glm::vec3        GetPosition() const   { return m_currentPose.position; }
    glm::vec3        GetForward() const;
    const CameraPose& GetPose() const      { return m_currentPose; }

    void BeginFocus(const CameraPose& focusPose, float seconds);
    void EndFocus(float seconds);
    bool IsFocusActive() const { return m_focus != FocusState::None; }
    bool IsMoving() const { return m_focus == FocusState::FlyingIn || m_focus == FocusState::FlyingOut; }

    void SetShake(const glm::vec3& positionOffset, float rollDeg);

    float     fovDeg = Config::kFovDeg;
    float     nearPlane = Config::kNearPlane;
    float     farPlane = Config::kFarPlane;
    glm::vec3 thirdPersonOffset{0.5f, 0.55f, 3.0f};
    float     planarMargin = 1.15f;

private:
    CameraPose ComputeFirstPerson(const Player& player) const;
    CameraPose ComputeThirdPerson(const Player& player, const Bounds& bounds) const;
    CameraPose ComputePlanar(ViewMode mode, const Bounds& bounds) const;
    glm::mat4  ComputeOrtho(ViewMode mode, const Bounds& bounds, float aspect) const;
    void       BuildMatrices(const CameraPose& pose, float aspect, bool ortho, const Bounds& bounds);

    enum class FocusState { None, FlyingIn, Holding, FlyingOut };

    ViewMode         m_mode = ViewMode::FirstPerson;
    ViewMode         m_lastPerspective = ViewMode::FirstPerson;
    FocusState       m_focus = FocusState::None;
    CameraTransition m_transition;
    CameraPose       m_focusPose;
    CameraPose       m_currentPose;
    glm::vec3        m_shakeOffset{0.0f};
    float            m_shakeRollDeg = 0.0f;
    glm::mat4        m_view{1.0f};
    glm::mat4        m_projection{1.0f};
    bool             m_ortho = false;
};
