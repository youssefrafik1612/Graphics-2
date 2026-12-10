#pragma once

#include "core/GL.h"
#include <glm/glm.hpp>
#include <array>

class Input
{
public:

    void Update(GLFWwindow* window);

    bool IsDown(int key) const;
    bool WasPressed(int key) const;
    bool WasReleased(int key) const;

    bool IsMouseDown(int button) const;
    bool WasMouseClicked(int button) const;

    glm::vec2 MousePosition() const { return m_mousePos; }

    float Axis(int positiveKey, int negativeKey) const;

    void AuditBegin();
    void AuditEnd();
    void AuditClearKeys();
    void AuditSetKey(int key, bool down);
    void AuditSetMouse(float x, float y, bool leftDown);
    void AuditAdvanceEdges();

private:
    bool m_auditDrive = false;
    static bool ValidKey(int key) { return key >= 0 && key <= GLFW_KEY_LAST; }
    static bool ValidButton(int b) { return b >= 0 && b <= GLFW_MOUSE_BUTTON_LAST; }

    std::array<bool, GLFW_KEY_LAST + 1>          m_keys{};
    std::array<bool, GLFW_KEY_LAST + 1>          m_prevKeys{};
    std::array<bool, GLFW_MOUSE_BUTTON_LAST + 1> m_mouse{};
    std::array<bool, GLFW_MOUSE_BUTTON_LAST + 1> m_prevMouse{};
    glm::vec2 m_mousePos{0.0f};
};
