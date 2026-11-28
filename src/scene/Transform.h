#pragma once
// =====================================================================
//  Transform.h  -  translation + rotation + scale = one model matrix.
//  Spec: "Place each model using its own model matrix".
//  Owner: WP1 (Player, Camera & Core)
// =====================================================================
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

struct Transform
{
    glm::vec3 position{0.0f};
    glm::vec3 rotationDeg{0.0f};  // Euler degrees, applied Y (yaw) * X (pitch) * Z (roll)
    glm::vec3 scale{1.0f};

    // T * Ry * Rx * Rz * S
    glm::mat4 GetMatrix() const
    {
        glm::mat4 m(1.0f);
        m = glm::translate(m, position);
        m = glm::rotate(m, glm::radians(rotationDeg.y), glm::vec3(0.0f, 1.0f, 0.0f));
        m = glm::rotate(m, glm::radians(rotationDeg.x), glm::vec3(1.0f, 0.0f, 0.0f));
        m = glm::rotate(m, glm::radians(rotationDeg.z), glm::vec3(0.0f, 0.0f, 1.0f));
        m = glm::scale(m, scale);
        return m;
    }
};
