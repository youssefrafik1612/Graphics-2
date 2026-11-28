#pragma once
// =====================================================================
//  CameraTypes.h  -  small shared camera types. Included by many modules,
//  so keep it tiny (no heavy includes).
//  Owner: WP1 (Player, Camera & Core)
// =====================================================================
#include <glm/glm.hpp>

// The 4 on-screen buttons map to: Top, Front, Side, and "Perspective"
// (which toggles FirstPerson <-> ThirdPerson).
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

// Bit for SceneObject::hiddenInViews (e.g. hide the ceiling in the Top view).
inline unsigned int ViewBit(ViewMode m) { return 1u << static_cast<unsigned int>(m); }

// Where a camera is and what it looks at.
struct CameraPose
{
    glm::vec3 position{0.0f, 1.6f, 3.0f};
    glm::vec3 target{0.0f, 1.6f, 0.0f};
    glm::vec3 up{0.0f, 1.0f, 0.0f};
    float     fovDeg = 60.0f;
};
