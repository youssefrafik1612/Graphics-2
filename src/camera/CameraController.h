#pragma once
// =====================================================================
//  CameraController.h  -  the camera attached to the player.
//
//  Spec:
//   * First-person (the player's eyes) and third-person (behind / over
//     the shoulder, upper body visible).
//   * 4 buttons: Top, Front, Side (each frames the WHOLE scene) and
//     Perspective (toggles the two perspective views). The player can
//     still move in every view and can return to normal navigation.
//   * Interaction: fly to the object's pose, then back (BeginFocus/EndFocus).
//   * Horror: camera shake (SetShake).
//  Owner: WP1 (Player, Camera & Core)
// =====================================================================
#include "camera/CameraTransition.h"
#include "camera/CameraTypes.h"
#include "core/Config.h"
#include "scene/Bounds.h"

#include <glm/glm.hpp>

class Player;

class CameraController
{
public:
    // Once per frame, AFTER the player moved. aspect = framebuffer width / height.
    void Update(const Player& player, const Bounds& bounds, float dt, float aspect);

    // ---- the 4 view buttons (keys Z / X / C / V and HUD clicks) ----
    // Top / Front / Side. Pressing the active one again returns to normal navigation.
    void PressViewButton(ViewMode planarView);
    // Perspective button: toggles First <-> Third person; from a planar view it
    // returns to the last perspective view.
    void PressPerspectiveButton();
    void SetViewMode(ViewMode mode);

    ViewMode GetViewMode() const   { return m_mode; }
    bool     IsFirstPerson() const { return m_mode == ViewMode::FirstPerson && !IsFocusActive(); }
    bool     IsOrthographic() const { return m_ortho; }

    // ---- results (valid after Update) ----
    const glm::mat4& GetView() const       { return m_view; }
    const glm::mat4& GetProjection() const { return m_projection; }
    glm::vec3        GetPosition() const   { return m_currentPose.position; }
    glm::vec3        GetForward() const;
    const CameraPose& GetPose() const      { return m_currentPose; }

    // ---- interaction focus (called by InteractionSystem, WP2) ----
    void BeginFocus(const CameraPose& focusPose, float seconds);  // fly from the current view to focusPose
    void EndFocus(float seconds);                                 // fly back to normal navigation
    bool IsFocusActive() const { return m_focus != FocusState::None; }  // from BeginFocus until back home
    bool IsMoving() const { return m_focus == FocusState::FlyingIn || m_focus == FocusState::FlyingOut; }

    // ---- horror (HorrorEffect, WP3) ----
    void SetShake(const glm::vec3& positionOffset, float rollDeg);

    // ---- tunables ----
    float     fovDeg = Config::kFovDeg;
    float     nearPlane = Config::kNearPlane;
    float     farPlane = Config::kFarPlane;
    glm::vec3 thirdPersonOffset{0.45f, 0.35f, 2.2f};  // right, up, behind the eyes (metres)
    float     planarMargin = 1.15f;                    // planar views show 15% more than the room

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
