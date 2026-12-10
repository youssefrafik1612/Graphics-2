#pragma once

#include <glm/glm.hpp>
#include <algorithm>

struct Bounds
{
    glm::vec2 min{-10.0f, -10.0f};
    glm::vec2 max{ 10.0f,  10.0f};
    float     height = 4.0f;

    static Bounds FromSize(float sizeX, float sizeZ, float roomHeight)
    {
        Bounds b;
        b.min = glm::vec2(-sizeX * 0.5f, -sizeZ * 0.5f);
        b.max = glm::vec2( sizeX * 0.5f,  sizeZ * 0.5f);
        b.height = roomHeight;
        return b;
    }

    glm::vec3 Center() const { return glm::vec3((min.x + max.x) * 0.5f, height * 0.5f, (min.y + max.y) * 0.5f); }
    glm::vec3 Size() const   { return glm::vec3(max.x - min.x, height, max.y - min.y); }

    bool Contains(const glm::vec3& p, float margin = 0.0f) const
    {
        return p.x >= min.x + margin && p.x <= max.x - margin &&
               p.z >= min.y + margin && p.z <= max.y - margin;
    }

    glm::vec3 Clamp(const glm::vec3& p, float margin = 0.0f) const
    {
        glm::vec3 r = p;
        r.x = std::min(std::max(r.x, min.x + margin), max.x - margin);
        r.z = std::min(std::max(r.z, min.y + margin), max.y - margin);
        return r;
    }
};
