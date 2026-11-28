#pragma once
// =====================================================================
//  CameraTransition.h  -  smoothly flies a camera from pose A to pose B.
//  Used for the interaction fly-in / fly-out.
//  Owner: WP1 (Player, Camera & Core)
// =====================================================================
#include "camera/CameraTypes.h"

class CameraTransition
{
public:
    // Begin a flight. seconds <= 0 jumps straight to `to`.
    void Start(const CameraPose& from, const CameraPose& to, float seconds);
    // Change the destination while flying (e.g. fly back to a player who moved).
    void SetTarget(const CameraPose& to) { m_to = to; }
    void Update(float dt);
    void Stop() { m_active = false; }

    CameraPose Current() const;
    bool       IsActive() const   { return m_active; }
    bool       IsFinished() const { return m_elapsed >= m_duration; }
    float      Progress() const;  // 0..1 (eased)

    // Interpolates position, target, up and fov. t in [0,1].
    static CameraPose Lerp(const CameraPose& a, const CameraPose& b, float t);

private:
    CameraPose m_from;
    CameraPose m_to;
    float      m_duration = 0.0f;
    float      m_elapsed = 0.0f;
    bool       m_active = false;
};
