#pragma once
// =====================================================================
//  UIButton.h  -  one on-screen button (Top / Front / Side / Perspective).
//  Spec: four separate buttons, pressable with keyboard keys
//  (keyboard + mouse is acceptable).
//  Owner: WP2 (Interactions & HUD)
// =====================================================================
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
    std::string label;             // "TOP"
    std::string keyHint;           // "Z"
    HUDAction   action = HUDAction::None;
    glm::vec2   position{0.0f};    // top-left corner, framebuffer pixels
    glm::vec2   size{130.0f, 44.0f};
    bool        active = false;    // this view is currently on
    bool        hovered = false;   // mouse is over it

    bool Contains(const glm::vec2& p) const
    {
        return p.x >= position.x && p.x <= position.x + size.x &&
               p.y >= position.y && p.y <= position.y + size.y;
    }
};
