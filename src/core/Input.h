#pragma once
// =====================================================================
//  Input.h  -  keyboard + mouse state, polled once per frame.
//  Use WasPressed() for toggles (fires once), IsDown() for holding.
//  Owner: WP1 (Player, Camera & Core)
// =====================================================================
#include "core/GL.h"
#include <glm/glm.hpp>
#include <array>

class Input
{
public:
    // Call once per frame, right after glfwPollEvents().
    void Update(GLFWwindow* window);

    bool IsDown(int key) const;       // held this frame
    bool WasPressed(int key) const;   // went down this frame (toggles, one-shot actions)
    bool WasReleased(int key) const;  // went up this frame

    bool IsMouseDown(int button) const;      // GLFW_MOUSE_BUTTON_LEFT, ...
    bool WasMouseClicked(int button) const;  // went down this frame

    // Cursor position in FRAMEBUFFER pixels, origin top-left (same space as the HUD).
    glm::vec2 MousePosition() const { return m_mousePos; }

    // +1 if positiveKey is held, -1 if negativeKey is held, 0 if both/neither.
    float Axis(int positiveKey, int negativeKey) const;

private:
    static bool ValidKey(int key) { return key >= 0 && key <= GLFW_KEY_LAST; }
    static bool ValidButton(int b) { return b >= 0 && b <= GLFW_MOUSE_BUTTON_LAST; }

    std::array<bool, GLFW_KEY_LAST + 1>          m_keys{};
    std::array<bool, GLFW_KEY_LAST + 1>          m_prevKeys{};
    std::array<bool, GLFW_MOUSE_BUTTON_LAST + 1> m_mouse{};
    std::array<bool, GLFW_MOUSE_BUTTON_LAST + 1> m_prevMouse{};
    glm::vec2 m_mousePos{0.0f};
};
