#include "ui/HUD.h"

#include "core/Config.h"
#include "core/GL.h"
#include "core/Input.h"

#include <glm/gtc/matrix_transform.hpp>

#include <cctype>

namespace
{
    // Printable name of a key ("Z"), following the keyboard layout.
    std::string KeyName(int key)
    {
        const char* name = glfwGetKeyName(key, 0);
        if (!name) return "?";
        std::string s(name);
        for (char& c : s) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        return s;
    }

    UIButton MakeButton(const std::string& label, int key, HUDAction action)
    {
        UIButton b;
        b.label = label;
        b.keyHint = KeyName(key);
        b.action = action;
        return b;
    }
}

bool HUD::Init()
{
    if (!m_shader.Load("shaders/ui.vert", "shaders/ui.frag")) return false;

    // Unit quad (0,0)-(1,1): scaled + offset per rectangle in the shader.
    const float quad[12] = { 0, 0,  1, 0,  1, 1,   0, 0,  1, 1,  0, 1 };
    glGenVertexArrays(1, &m_quadVAO);
    glGenBuffers(1, &m_quadVBO);
    glBindVertexArray(m_quadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), nullptr);
    glBindVertexArray(0);

    if (!m_text.Init()) return false;

    m_buttons.clear();
    m_buttons.push_back(MakeButton("TOP",         Keys::ViewTop,         HUDAction::ViewTop));
    m_buttons.push_back(MakeButton("FRONT",       Keys::ViewFront,       HUDAction::ViewFront));
    m_buttons.push_back(MakeButton("SIDE",        Keys::ViewSide,        HUDAction::ViewSide));
    m_buttons.push_back(MakeButton("PERSPECTIVE", Keys::ViewPerspective, HUDAction::ViewPerspective));
    return true;
}

void HUD::Release()
{
    m_text.Release();
    if (m_quadVBO) glDeleteBuffers(1, &m_quadVBO);
    if (m_quadVAO) glDeleteVertexArrays(1, &m_quadVAO);
    m_quadVBO = m_quadVAO = 0;
    m_shader.Release();
}

void HUD::Layout(int fbWidth, int fbHeight)
{
    // TODO(WP2): place the 4 buttons (m_buttons[i].position / .size), e.g. a row
    //   centred at the bottom of the screen with a small gap. Scale them with the
    //   window (fbHeight / 720.0f) so they stay readable on big screens.
    (void)fbWidth;
    (void)fbHeight;
}

HUDAction HUD::HandleMouse(const Input& input)
{
    // TODO(WP2): for every button: hovered = Contains(input.MousePosition());
    //   if input.WasMouseClicked(GLFW_MOUSE_BUTTON_LEFT) on a button -> return its action.
    (void)input;
    return HUDAction::None;
}

void HUD::Draw(const HUDState& state, int fbWidth, int fbHeight)
{
    // TODO(WP2): BeginUI(fbWidth, fbHeight); then
    //   * the 4 buttons: DrawRect for the background (brighter when active / hovered),
    //     DrawString for the label + key hint. Mark a button active when it matches
    //     state.viewMode (Perspective is active in First/Third person).
    //   * top-left: state.sceneName, ViewModeName(state.viewMode), "HORROR" when state.horrorOn
    //   * centre-bottom: state.prompt (when not empty)
    //   * the toast message while HasMessage()
    //   * a controls list while state.showHelp (F1)
    //   EndUI();
    //   Style to match the theme (circus poster): deep red buttons (0.45, 0.05, 0.05, 0.85)
    //   with a gold border (0.85, 0.65, 0.25) and cream text (0.95, 0.9, 0.75); the
    //   active one gold-filled. When horror is on, tint the HUD redder / let it flicker.
    (void)state;
    (void)fbWidth;
    (void)fbHeight;
}

void HUD::ShowMessage(const std::string& text, float seconds)
{
    m_message = text;
    m_messageTimer = seconds;
}

void HUD::Update(float dt)
{
    if (m_messageTimer > 0.0f) m_messageTimer -= dt;
}

void HUD::BeginUI(int fbWidth, int fbHeight)
{
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    m_shader.use();
    // Pixel coordinates, origin top-left, y down.
    m_shader.setMat4("projection", glm::ortho(0.0f, static_cast<float>(fbWidth),
                                              static_cast<float>(fbHeight), 0.0f, -1.0f, 1.0f));
}

void HUD::EndUI()
{
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}

void HUD::DrawRect(float x, float y, float w, float h, const glm::vec4& color)
{
    m_shader.setVec2("offset", x, y);
    m_shader.setVec2("scale", w, h);
    m_shader.setVec4("color", color);
    m_shader.setBool("useTexture", false);
    glBindVertexArray(m_quadVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

void HUD::DrawString(const std::string& text, float x, float y, float scale, const glm::vec4& color)
{
    m_text.Draw(m_shader, text, x, y, scale, color);
}

float HUD::TextWidth(const std::string& text, float scale) const
{
    return m_text.MeasureWidth(text, scale);
}
