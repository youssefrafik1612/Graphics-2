#include "camera/CameraController.h"

#include "core/MathUtils.h"
#include "player/Player.h"

#include <glm/gtc/matrix_transform.hpp>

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

    // 3) TODO(WP1): horror camera shake. Add m_shakeOffset to pose.position (and
    //    pose.target so the view doesn't swing wildly) and roll pose.up by
    //    m_shakeRollDeg around the view direction (glm::rotate on the up vector).

    m_currentPose = pose;
    BuildMatrices(pose, aspect, ortho, bounds);
}

void CameraController::PressViewButton(ViewMode planarView)
{
    // TODO(WP1): spec "the player must be able to return to normal navigation":
    //   if planarView is already active -> SetViewMode(m_lastPerspective)
    //   else                             -> SetViewMode(planarView)
    // TEMP: just switch.
    SetViewMode(planarView);
}

void CameraController::PressPerspectiveButton()
{
    // TODO(WP1): from Top/Front/Side return to m_lastPerspective; otherwise toggle
    //   FirstPerson <-> ThirdPerson.
    // TEMP: plain toggle.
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
    // TODO(WP1): over-the-shoulder camera, the player's upper body must be visible:
    //   position = eye + right * offset.x + up * offset.y - lookDirection * offset.z
    //   target   = eye + lookDirection * (a few metres)
    //   keep the camera inside the room: bounds.Clamp(position, small margin)
    //   (so walls never get between the camera and the player).
    // TEMP: same as first person.
    (void)bounds;
    return ComputeFirstPerson(player);
}

CameraPose CameraController::ComputePlanar(ViewMode mode, const Bounds& bounds) const
{
    // TODO(WP1): one pose per planar view, all looking at bounds.Center():
    //   Top  : straight down from above the ceiling. up = (0,0,-1) (world-up is parallel to the view!)
    //   Front: from the +Z side looking toward -Z. up = (0,1,0)
    //   Side : from the +X side looking toward -X. up = (0,1,0)
    //   Stand far enough away that the near plane doesn't cut the room.
    // TEMP: every planar view is a top view.
    (void)mode;
    const glm::vec3 c = bounds.Center();
    CameraPose pose;
    pose.position = glm::vec3(c.x, bounds.height + 20.0f, c.z);
    pose.target = glm::vec3(c.x, 0.0f, c.z);
    pose.up = glm::vec3(0.0f, 0.0f, -1.0f);
    pose.fovDeg = fovDeg;
    return pose;
}

glm::mat4 CameraController::ComputeOrtho(ViewMode mode, const Bounds& bounds, float aspect) const
{
    // TODO(WP1): spec "each view must frame the whole scene":
    //   pick the two room dimensions this view sees (Top: x & z, Front: x & height,
    //   Side: z & height), multiply by planarMargin, then widen whichever side is
    //   needed so the box matches `aspect` (no stretching):
    //     halfW = max(w/2, h/2 * aspect); halfH = halfW / aspect;
    //   return glm::ortho(-halfW, halfW, -halfH, halfH, nearPlane, farPlane);
    // TEMP: a fixed box that ignores the room size and the aspect ratio.
    (void)mode;
    (void)bounds;
    (void)aspect;
    return glm::ortho(-12.0f, 12.0f, -12.0f, 12.0f, nearPlane, farPlane);
}

void CameraController::BuildMatrices(const CameraPose& pose, float aspect, bool ortho, const Bounds& bounds)
{
    m_view = glm::lookAt(pose.position, pose.target, pose.up);
    m_projection = ortho ? ComputeOrtho(m_mode, bounds, aspect)
                         : glm::perspective(glm::radians(pose.fovDeg), aspect, nearPlane, farPlane);
    m_ortho = ortho;
}
