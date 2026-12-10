#include "core/Input.h"

void Input::Update(GLFWwindow* window)
{
    if (m_auditDrive) return;

    m_prevKeys  = m_keys;
    m_prevMouse = m_mouse;
    if (!window) return;

    for (int k = GLFW_KEY_SPACE; k <= GLFW_KEY_LAST; ++k)
        m_keys[k] = glfwGetKey(window, k) == GLFW_PRESS;

    for (int b = 0; b <= GLFW_MOUSE_BUTTON_LAST; ++b)
        m_mouse[b] = glfwGetMouseButton(window, b) == GLFW_PRESS;

    double cx = 0.0, cy = 0.0;
    glfwGetCursorPos(window, &cx, &cy);
    int winW = 1, winH = 1, fbW = 1, fbH = 1;
    glfwGetWindowSize(window, &winW, &winH);
    glfwGetFramebufferSize(window, &fbW, &fbH);
    const float sx = winW > 0 ? static_cast<float>(fbW) / static_cast<float>(winW) : 1.0f;
    const float sy = winH > 0 ? static_cast<float>(fbH) / static_cast<float>(winH) : 1.0f;
    m_mousePos = glm::vec2(static_cast<float>(cx) * sx, static_cast<float>(cy) * sy);
}

void Input::AuditBegin()
{
    m_auditDrive = true;
    AuditClearKeys();
}

void Input::AuditEnd()
{
    m_auditDrive = false;
    AuditClearKeys();
}

void Input::AuditClearKeys()
{
    m_keys.fill(false);
    m_mouse.fill(false);
}

void Input::AuditSetKey(int key, bool down)
{
    if (!ValidKey(key)) return;
    m_keys[key] = down;
}

void Input::AuditSetMouse(float x, float y, bool leftDown)
{
    m_mousePos = glm::vec2(x, y);
    m_mouse[GLFW_MOUSE_BUTTON_LEFT] = leftDown;
}

void Input::AuditAdvanceEdges()
{
    m_prevKeys = m_keys;
    m_prevMouse = m_mouse;
}

bool Input::IsDown(int key) const      { return ValidKey(key) && m_keys[key]; }
bool Input::WasPressed(int key) const  { return ValidKey(key) && m_keys[key] && !m_prevKeys[key]; }
bool Input::WasReleased(int key) const { return ValidKey(key) && !m_keys[key] && m_prevKeys[key]; }

bool Input::IsMouseDown(int button) const     { return ValidButton(button) && m_mouse[button]; }
bool Input::WasMouseClicked(int button) const { return ValidButton(button) && m_mouse[button] && !m_prevMouse[button]; }

float Input::Axis(int positiveKey, int negativeKey) const
{
    float v = 0.0f;
    if (IsDown(positiveKey)) v += 1.0f;
    if (IsDown(negativeKey)) v -= 1.0f;
    return v;
}
