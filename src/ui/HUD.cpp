#include "ui/HUD.h"

#include "core/Config.h"
#include "core/GL.h"
#include "core/Input.h"
#include "core/MathUtils.h"

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>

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

    // ---- theme: old circus poster ----
    const glm::vec4 kRed      (0.45f, 0.05f, 0.05f, 0.85f);
    const glm::vec4 kRedHover (0.62f, 0.10f, 0.08f, 0.92f);
    const glm::vec4 kGold     (0.85f, 0.65f, 0.25f, 1.00f);
    const glm::vec4 kCream    (0.95f, 0.90f, 0.75f, 1.00f);
    const glm::vec4 kDarkText (0.18f, 0.05f, 0.03f, 1.00f);
    const glm::vec4 kPanel    (0.05f, 0.02f, 0.02f, 0.70f);
    const glm::vec4 kBlood    (0.90f, 0.08f, 0.06f, 1.00f);

    constexpr float kGlyphHeight = 7.0f;   // stb_easy_font capital height at scale 1

    float g_hudClock = 0.0f;               // advanced in HUD::Update (flicker / pulses)
    float g_uiScale = 1.0f;                // set in HUD::Layout (1 at 720 p)

    bool IsActiveButton(HUDAction action, ViewMode mode)
    {
        switch (action)
        {
        case HUDAction::ViewTop:         return mode == ViewMode::Top;
        case HUDAction::ViewFront:       return mode == ViewMode::Front;
        case HUDAction::ViewSide:        return mode == ViewMode::Side;
        case HUDAction::ViewPerspective: return mode == ViewMode::FirstPerson || mode == ViewMode::ThirdPerson;
        default:                         return false;
        }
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
    // One row of 4 buttons, centred at the bottom. Everything scales with the
    // window height so the HUD stays readable on big screens (1.0 at 720 p).
    g_uiScale = std::max(0.75f, static_cast<float>(fbHeight) / 720.0f);
    const float ui = g_uiScale;

    const float w = 150.0f * ui;
    const float h = 50.0f * ui;
    const float gap = 14.0f * ui;
    const float bottomMargin = 18.0f * ui;

    const float count = static_cast<float>(m_buttons.size());
    const float rowWidth = count * w + (count - 1.0f) * gap;
    float x = (static_cast<float>(fbWidth) - rowWidth) * 0.5f;
    const float y = static_cast<float>(fbHeight) - h - bottomMargin;

    for (UIButton& b : m_buttons)
    {
        b.position = glm::vec2(x, y);
        b.size = glm::vec2(w, h);
        x += w + gap;
    }
}

HUDAction HUD::HandleMouse(const Input& input)
{
    // Spec: the buttons can be pressed with the keyboard (Application) AND the mouse (here).
    const glm::vec2 mouse = input.MousePosition();
    const bool clicked = input.WasMouseClicked(GLFW_MOUSE_BUTTON_LEFT);

    HUDAction result = HUDAction::None;
    for (UIButton& b : m_buttons)
    {
        b.hovered = b.Contains(mouse);
        if (b.hovered && clicked) result = b.action;
    }
    return result;
}

void HUD::Draw(const HUDState& state, int fbWidth, int fbHeight)
{
    const float ui = g_uiScale;
    const float W = static_cast<float>(fbWidth);
    const float H = static_cast<float>(fbHeight);

    // Horror: the HUD turns blood red and flickers like a dying bulb.
    float flicker = 1.0f;
    if (state.horrorOn)
    {
        const float n = MathUtils::Noise1D(g_hudClock * 9.0f);       // -1..1
        flicker = n < -0.75f ? 0.25f : 0.80f + 0.20f * n;           // rare deep drops
    }
    auto fade = [flicker](glm::vec4 c) { c.a *= flicker; return c; };
    const glm::vec4 border = state.horrorOn ? kBlood : kGold;
    const glm::vec4 text = state.horrorOn ? glm::vec4(1.0f, 0.75f, 0.70f, 1.0f) : kCream;

    // A rectangle with a 2 px frame around it.
    auto frame = [&](float x, float y, float w, float h, const glm::vec4& fill, const glm::vec4& edge)
    {
        const float t = std::max(1.0f, 2.0f * ui);
        DrawRect(x, y, w, h, fill);
        DrawRect(x, y, w, t, edge);
        DrawRect(x, y + h - t, w, t, edge);
        DrawRect(x, y, t, h, edge);
        DrawRect(x + w - t, y, t, h, edge);
    };
    // Text centred horizontally on cx, top at y.
    auto centred = [&](const std::string& s, float cx, float y, float scale, const glm::vec4& c)
    {
        DrawString(s, cx - TextWidth(s, scale) * 0.5f, y, scale, c);
    };

    BeginUI(fbWidth, fbHeight);

    // ---------------------------------------------------------------- the 4 view buttons
    const bool firstPerson = state.viewMode == ViewMode::FirstPerson;
    for (UIButton& b : m_buttons)
    {
        b.active = IsActiveButton(b.action, state.viewMode);

        glm::vec4 fill = b.active ? kGold : (b.hovered ? kRedHover : kRed);
        if (state.horrorOn && !b.active) fill = glm::vec4(0.30f, 0.02f, 0.02f, 0.85f);
        frame(b.position.x, b.position.y, b.size.x, b.size.y, fade(fill), fade(border));

        const glm::vec4 labelColor = b.active ? kDarkText : text;
        const float cx = b.position.x + b.size.x * 0.5f;

        // Label (shrinks if it would not fit, e.g. PERSPECTIVE on a small window).
        float labelScale = 2.0f * ui;
        const float maxWidth = b.size.x - 12.0f * ui;
        const float labelWidth = TextWidth(b.label, labelScale);
        if (labelWidth > maxWidth) labelScale *= maxWidth / labelWidth;
        centred(b.label, cx, b.position.y + 10.0f * ui, labelScale, fade(labelColor));

        // Key hint; the Perspective button also says which camera is on.
        std::string hint = "[" + b.keyHint + "]";
        if (b.action == HUDAction::ViewPerspective && b.active)
            hint += firstPerson ? "  1st person" : "  3rd person";
        centred(hint, cx, b.position.y + b.size.y - (kGlyphHeight * 1.5f + 9.0f) * ui,
                1.5f * ui, fade(labelColor));
    }

    // ---------------------------------------------------------------- top-left status panel
    {
        const float pad = 12.0f * ui;
        const float x = 16.0f * ui;
        const float y = 16.0f * ui;
        const std::string title = state.sceneName.empty() ? "The Last Show" : state.sceneName;
        const std::string view = ViewModeName(state.viewMode);

        const float titleScale = 3.0f * ui;
        const float lineScale = 2.0f * ui;
        const float panelW = std::max(TextWidth(title, titleScale), TextWidth("HORROR  [H]", lineScale)) + 2.0f * pad;
        const float panelH = (state.horrorOn ? 3.0f : 2.0f) * 22.0f * ui + 2.0f * pad;

        frame(x, y, panelW, panelH, fade(kPanel), fade(border));
        DrawString(title, x + pad, y + pad, titleScale, fade(border));
        DrawString(view, x + pad, y + pad + 30.0f * ui, lineScale, fade(text));
        if (state.horrorOn)
        {
            // Slow pulse so it reads as alive.
            const float pulse = 0.55f + 0.45f * std::sin(g_hudClock * 5.0f);
            DrawString("HORROR  [H]", x + pad, y + pad + 52.0f * ui, lineScale,
                       glm::vec4(kBlood.r, kBlood.g, kBlood.b, pulse * flicker));
        }
    }

    // ---------------------------------------------------------------- top-right: FPS + help hint
    {
        char fps[32];
        std::snprintf(fps, sizeof(fps), "%.0f FPS", state.fps);
        const float s = 1.5f * ui;
        DrawString(fps, W - TextWidth(fps, s) - 16.0f * ui, 16.0f * ui, s, glm::vec4(text.r, text.g, text.b, 0.7f));
        if (!state.showHelp)
        {
            const std::string hint = "F1  controls";
            DrawString(hint, W - TextWidth(hint, s) - 16.0f * ui, 34.0f * ui, s,
                       glm::vec4(text.r, text.g, text.b, 0.7f));
        }
    }

    // ---------------------------------------------------------------- "Press E" prompt (above the buttons)
    if (!state.prompt.empty() && !m_buttons.empty())
    {
        const float s = 2.5f * ui;
        const float pad = 10.0f * ui;
        const float w = TextWidth(state.prompt, s) + 2.0f * pad;
        const float h = kGlyphHeight * s + 2.0f * pad;
        const float x = (W - w) * 0.5f;
        const float y = m_buttons.front().position.y - h - 16.0f * ui;

        const float pulse = 0.75f + 0.25f * std::sin(g_hudClock * 4.0f);  // same rhythm as the object glow
        frame(x, y, w, h, fade(kPanel), fade(glm::vec4(border.r, border.g, border.b, pulse)));
        DrawString(state.prompt, x + pad, y + pad, s, fade(text));
    }

    // ---------------------------------------------------------------- toast ("Backstage", "HORROR ON", "Top view")
    if (HasMessage())
    {
        const float alpha = MathUtils::Clamp01(m_messageTimer / 0.4f);  // fades out in the last 0.4 s
        const float s = 4.0f * ui;
        const float y = H * 0.22f;
        const float w = TextWidth(m_message, s);
        // Dark band behind it so it reads on any background.
        DrawRect((W - w) * 0.5f - 20.0f * ui, y - 12.0f * ui, w + 40.0f * ui, kGlyphHeight * s + 24.0f * ui,
                 glm::vec4(kPanel.r, kPanel.g, kPanel.b, kPanel.a * alpha));
        centred(m_message, W * 0.5f, y, s, glm::vec4(border.r, border.g, border.b, alpha));
    }

    // ---------------------------------------------------------------- controls (F1)
    if (state.showHelp)
    {
        // Two columns drawn at fixed x positions (the font is proportional,
        // so padding with spaces would not line up).
        struct HelpLine { const char* key; const char* action; };
        static const HelpLine kLines[] = {
            { "W A S D", "move" },
            { "Arrows",  "turn / look" },
            { "Shift",   "run" },
            { "E",       "interact" },
            { "1 / 2",   "Big Top / Backstage" },
            { "Z X C",   "Top / Front / Side" },
            { "V",       "1st <-> 3rd person" },
            { "H",       "horror on / off" },
            { "F",       "flashlight" },
            { "+ / -",   "light brightness" },
            { "B",       "light colour" },
            { "L",       "auto lights" },
            { "K",       "moonlight" },
            { "G",       "light gizmos" },
            { "F1",      "hide help" },
            { "Esc",     "quit" },
        };
        const int count = static_cast<int>(sizeof(kLines) / sizeof(kLines[0]));
        const float s = 1.8f * ui;
        const float lineH = 20.0f * ui;
        const float pad = 14.0f * ui;
        const float columnGap = 18.0f * ui;
        const std::string title = "CONTROLS";

        float keyW = 0.0f;
        float actionW = 0.0f;
        for (int i = 0; i < count; ++i)
        {
            keyW = std::max(keyW, TextWidth(kLines[i].key, s));
            actionW = std::max(actionW, TextWidth(kLines[i].action, s));
        }
        const float w = std::max(keyW + columnGap + actionW, TextWidth(title, s)) + 2.0f * pad;
        const float h = (count + 1) * lineH + 2.0f * pad;
        const float x = W - w - 16.0f * ui;
        const float y = 40.0f * ui;
        const float keyX = x + pad;
        const float actionX = keyX + keyW + columnGap;

        frame(x, y, w, h, glm::vec4(kPanel.r, kPanel.g, kPanel.b, 0.85f), border);
        DrawString(title, keyX, y + pad, s, border);
        for (int i = 0; i < count; ++i)
        {
            const float rowY = y + pad + (i + 1) * lineH;
            DrawString(kLines[i].key, keyX, rowY, s, border);
            DrawString(kLines[i].action, actionX, rowY, s, text);
        }
    }

    EndUI();
}

void HUD::ShowMessage(const std::string& text, float seconds)
{
    m_message = text;
    m_messageTimer = seconds;
}

void HUD::Update(float dt)
{
    g_hudClock += dt;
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
