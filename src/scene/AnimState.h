#pragma once

#include <glm/glm.hpp>

struct AnimState
{
    glm::vec3 offset{0.0f};
    glm::vec3 rotationDeg{0.0f};
    glm::vec3 scale{1.0f};
    glm::vec4 tint{1.0f};

    void Reset() { *this = AnimState{}; }
};
