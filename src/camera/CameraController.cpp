#include "camera/CameraController.h"

#include "core/MathUtils.h"
#include "player/Player.h"

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>

void CameraController::Update(const Player& player, const Bounds& bounds, float dt, float aspect)
{
    // 1) Where the camera is for the current view mode.
    CameraPose modePose;
    bool ortho = false;
    switch (m_mode)
    {
    case ViewMode::FirstPerson: modePose = ComputeFirstPerson(player); break;
    case ViewMode::ThirdPerson: modePose = ComputeThirdPerson(player, bounds); break;
    default:                    modePose = ComputePlanar(m_mode, bounds); ortho = true; break;
    }

    // 2) An interaction focus overrides it (always a perspective camera).
    CameraPose pose = modePose;
    if (m_focus != FocusState::None)
    {
        ortho = false;
        if (m_focus == FocusState::Holding)
        {
            pose = m_focusPose;
        }
        else
        {
            if (m_focus == FocusState::FlyingOut)
                m_transition.SetTarget(modePose);  // fly back to wherever "home" is now
            m_transition.Update(dt);
            pose = m_transition.Current();
            if (m_transition.IsFinished())
            {
                m_transition.Stop();
                if (m_focus == FocusState::FlyingIn)
                {
                    m_focus = FocusState::Holding;
                    pose = m_focusPose;
                }
                else
                {
                    m_focus = FocusState::None;
                    pose = modePose;
                    ortho = IsPlanarView(m_mode);
                }
            }
        }
    }

    // 3) Horror camera shake (values come from HorrorEffect, zero when horror is off).
    //    Move position and target together so the view trembles instead of swinging,
    //    and roll the up vector around the view direction for an uneasy tilt.
    pose.position += m_shakeOffset;
    pose.target   += m_shakeOffset;
    if (m_shakeRollDeg != 0.0f)
    {
        const glm::vec3 viewDir = pose.target - pose.position;
        if (glm::length(viewDir) > 1e-5f)
        {
            const glm::mat4 roll = glm::rotate(glm::mat4(1.0f), glm::radians(m_shakeRollDeg), glm::normalize(viewDir));
            pose.up = glm::normalize(glm::vec3(roll * glm::vec4(pose.up, 0.0f)));
        }
    }

    m_currentPose = pose;
    BuildMatrices(pose, aspect, ortho, bounds);
}

void CameraController::PressViewButton(ViewMode planarView)
{
    // Spec: "the player must be able to return to normal navigation":
    // pressing the active planar button again goes back to the last perspective view.
    if (!IsPlanarView(planarView)) return;
    if (m_mode == planarView) SetViewMode(m_lastPerspective);
    else                      SetViewMode(planarView);
}

void CameraController::PressPerspectiveButton()
{
    // From Top / Front / Side: back to normal navigation (the last perspective view).
    // Otherwise: toggle the two perspective views, First <-> Third person.
    if (IsPlanarView(m_mode))
        SetViewMode(m_lastPerspective);
    else
        SetViewMode(m_mode == ViewMode::FirstPerson ? ViewMode::ThirdPerson : ViewMode::FirstPerson);
}

void CameraController::SetViewMode(ViewMode mode)
{
    m_mode = mode;
    if (!IsPlanarView(mode)) m_lastPerspective = mode;
}

glm::vec3 CameraController::GetForward() const
{
    const glm::vec3 d = m_currentPose.target - m_currentPose.position;
    return glm::length(d) > 1e-5f ? glm::normalize(d) : glm::vec3(0.0f, 0.0f, -1.0f);
}

void CameraController::BeginFocus(const CameraPose& focusPose, float seconds)
{
    m_focusPose = focusPose;
    m_transition.Start(m_currentPose, focusPose, seconds);
    m_focus = FocusState::FlyingIn;
}

void CameraController::EndFocus(float seconds)
{
    if (m_focus == FocusState::None) return;
    m_transition.Start(m_currentPose, m_currentPose, seconds);  // target is refreshed every Update
    m_focus = FocusState::FlyingOut;
}

void CameraController::SetShake(const glm::vec3& positionOffset, float rollDeg)
{
    m_shakeOffset = positionOffset;
    m_shakeRollDeg = rollDeg;
}

CameraPose CameraController::ComputeFirstPerson(const Player& player) const
{
    CameraPose pose;
    pose.position = player.GetEyePosition();
    pose.target = pose.position + player.GetLookDirection();
    pose.up = glm::vec3(0.0f, 1.0f, 0.0f);
    pose.fovDeg = fovDeg;
    return pose;
}

CameraPose CameraController::ComputeThirdPerson(const Player& player, const Bounds& bounds) const
{
    // Over-the-shoulder camera: behind the eyes, a bit up and to the right, so the
    // player's upper body is visible. It follows where the player looks (incl. pitch).
    const glm::vec3 eye   = player.GetEyePosition();
    const glm::vec3 look  = player.GetLookDirection();
    const glm::vec3 right = player.GetRight();
    const glm::vec3 up(0.0f, 1.0f, 0.0f);

    // The "arm" goes from the shoulder backwards. Near a wall we shorten it (instead of
    // letting the camera go through the wall), so a wall never hides the player.
    const glm::vec3 shoulder = eye + right * thirdPersonOffset.x + up * thirdPersonOffset.y;
    const float wallMargin = 0.2f;
    float arm = thirdPersonOffset.z;
    while (arm > 0.3f && !bounds.Contains(shoulder - look * arm, wallMargin))
        arm -= 0.05f;

    // 0 = full distance, 1 = squashed against the wall. When squashed, lift the camera
    // a little and aim it more at the player's chest, so the upper body stays in frame.
    const float closeness = glm::clamp(1.0f - arm / thirdPersonOffset.z, 0.0f, 1.0f);
    const glm::vec3 farTarget  = eye + right * thirdPersonOffset.x + look * 4.0f - up * 0.6f;  // over the shoulder, looking a bit down
    const glm::vec3 nearTarget = eye - up * 0.4f;                                   // the player's chest

    CameraPose pose;
    pose.position = shoulder - look * arm + up * (0.6f * closeness);
    pose.target   = glm::mix(farTarget, nearTarget, closeness);

    // Safety: always inside the room and below the ceiling.
    pose.position = bounds.Clamp(pose.position, wallMargin);
    pose.position.y = glm::clamp(pose.position.y, 0.3f, bounds.height - 0.2f);

    pose.up = up;
    pose.fovDeg = fovDeg;
    return pose;
}

CameraPose CameraController::ComputePlanar(ViewMode mode, const Bounds& bounds) const
{
    // All planar views look at the room's centre from far outside it (orthographic,
    // so the distance doesn't change the size, it only keeps the room in front of the
    // near plane). The renderer hides the ceiling / front wall / side wall in these views.
    const glm::vec3 c = bounds.Center();
    const glm::vec3 size = bounds.Size();
    const float away = std::max(size.x, std::max(size.y, size.z)) + 20.0f;

    CameraPose pose;
    pose.target = c;
    pose.fovDeg = fovDeg;
    switch (mode)
    {
    case ViewMode::Top:    // straight down; world-up is parallel to the view, so screen-up = -Z
        pose.position = glm::vec3(c.x, bounds.height + away, c.z);
        pose.up = glm::vec3(0.0f, 0.0f, -1.0f);
        break;
    case ViewMode::Front:  // from the +Z side (where the player enters) toward -Z
        pose.position = glm::vec3(c.x, c.y, bounds.max.y + away);
        pose.up = glm::vec3(0.0f, 1.0f, 0.0f);
        break;
    case ViewMode::Side:   // from the +X side toward -X
    default:
        pose.position = glm::vec3(bounds.max.x + away, c.y, c.z);
        pose.up = glm::vec3(0.0f, 1.0f, 0.0f);
        break;
    }
    return pose;
}

glm::mat4 CameraController::ComputeOrtho(ViewMode mode, const Bounds& bounds, float aspect) const
{
    // Spec: "each view must frame the whole scene". Pick the two room sizes this view
    // sees, add a margin, then widen one side so the box matches the window shape
    // (no stretching on any window size).
    const glm::vec3 size = bounds.Size();  // x, height, z
    float w = size.x, h = size.z;          // Top: x across, z up the screen
    if (mode == ViewMode::Front) { w = size.x; h = size.y; }
    if (mode == ViewMode::Side)  { w = size.z; h = size.y; }
    w *= planarMargin;
    h *= planarMargin;

    if (aspect <= 0.0f) aspect = 1.0f;
    const float halfW = std::max(w * 0.5f, h * 0.5f * aspect);
    const float halfH = halfW / aspect;
    return glm::ortho(-halfW, halfW, -halfH, halfH, nearPlane, farPlane);
}

void CameraController::BuildMatrices(const CameraPose& pose, float aspect, bool ortho, const Bounds& bounds)
{
    m_view = glm::lookAt(pose.position, pose.target, pose.up);
    m_projection = ortho ? ComputeOrtho(m_mode, bounds, aspect)
                         : glm::perspective(glm::radians(pose.fovDeg), aspect, nearPlane, farPlane);
    m_ortho = ortho;
}
