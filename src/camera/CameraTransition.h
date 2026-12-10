#pragma once

#include "camera/CameraTypes.h"

class CameraTransition
{
public:

    void Start(const CameraPose& from, const CameraPose& to, float seconds);

    void SetTarget(const CameraPose& to) { m_to = to; }
    void Update(float dt);
    void Stop() { m_active = false; }

    CameraPose Current() const;
    bool       IsActive() const   { return m_active; }
    bool       IsFinished() const { return m_elapsed >= m_duration; }
    float      Progress() const;

    static CameraPose Lerp(const CameraPose& a, const CameraPose& b, float t);

private:
    CameraPose m_from;
    CameraPose m_to;
    float      m_duration = 0.0f;
    float      m_elapsed = 0.0f;
    bool       m_active = false;
};
