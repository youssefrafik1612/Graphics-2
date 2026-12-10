#pragma once

#include <glm/glm.hpp>
#include <string>

enum class HUDAction
{
    None,
    ViewTop,
    ViewFront,
    ViewSide,
    ViewPerspective
};

struct UIButton
{
    std::string label;
    std::string keyHint;
    HUDAction   action = HUDAction::None;
    glm::vec2   position{0.0f};
    glm::vec2   size{130.0f, 44.0f};
    bool        active = false;
    bool        hovered = false;

    bool Contains(const glm::vec2& p) const
    {
        return p.x >= position.x && p.x <= position.x + size.x &&
               p.y >= position.y && p.y <= position.y + size.y;
    }
};
