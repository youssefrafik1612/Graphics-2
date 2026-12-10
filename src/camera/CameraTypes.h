#pragma once

#include <glm/glm.hpp>

enum class ViewMode
{
    FirstPerson = 0,
    ThirdPerson,
    Top,
    Front,
    Side,
    Count
};

inline const char* ViewModeName(ViewMode m)
{
    switch (m)
    {
    case ViewMode::FirstPerson: return "First person";
    case ViewMode::ThirdPerson: return "Third person";
    case ViewMode::Top:         return "Top view";
    case ViewMode::Front:       return "Front view";
    case ViewMode::Side:        return "Side view";
    default:                    return "?";
    }
}

inline bool IsPlanarView(ViewMode m)
{
    return m == ViewMode::Top || m == ViewMode::Front || m == ViewMode::Side;
}

inline unsigned int ViewBit(ViewMode m) { return 1u << static_cast<unsigned int>(m); }

struct CameraPose
{
    glm::vec3 position{0.0f, 1.6f, 3.0f};
    glm::vec3 target{0.0f, 1.6f, 0.0f};
    glm::vec3 up{0.0f, 1.0f, 0.0f};
    float     fovDeg = 60.0f;
};
