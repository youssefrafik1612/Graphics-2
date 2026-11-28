#pragma once
// =====================================================================
//  AnimState.h  -  the part of an object an animation is allowed to
//  change. It sits ON TOP of the object's base Transform, so "reset to
//  the initial state" (spec) is simply AnimState::Reset().
//  Owner: WP2 (Interactions & HUD)
// =====================================================================
#include <glm/glm.hpp>

struct AnimState
{
    glm::vec3 offset{0.0f};       // extra translation (metres, world axes)
    glm::vec3 rotationDeg{0.0f};  // extra rotation around SceneObject::pivot (Euler degrees)
    glm::vec3 scale{1.0f};        // extra scale multiplier
    glm::vec4 tint{1.0f};         // colour multiplier (rgb) + opacity (a)

    void Reset() { *this = AnimState{}; }
};
