#pragma once
// =====================================================================
//  HUD.h  -  2D overlay: the 4 view buttons, scene name, current view,
//  horror state, "Press E" prompt, help, short toast messages.
//  Coordinates: framebuffer pixels, origin top-left.
//  Owner: WP2 (Interactions & HUD)
// =====================================================================
#include "camera/CameraTypes.h"
#include "render/Shader.h"
#include "ui/TextRenderer.h"
#include "ui/UIButton.h"

#include <glm/glm.hpp>
#include <string>
#include <vector>

class Input;

// Everything the HUD shows this frame (filled by the Application).
struct HUDState
{
    std::string sceneName;
    ViewMode    viewMode = ViewMode::FirstPerson;
    bool        horrorOn = false;
    std::string prompt;          // "Press E to ..." when an interactable is in range
    bool        showHelp = false;
    float       fps = 0.0f;
};

class HUD
{
public:
    bool Init();     // UI shader, quad, text renderer, the 4 buttons
    void Release();

    // WP2: position the 4 buttons for this framebuffer size (called every frame).
    void Layout(int fbWidth, int fbHeight);
    // WP2: hover highlight + click. Returns the clicked button's action, or HUDAction::None.
    HUDAction HandleMouse(const Input& input);
    // WP2: draw everything in HUDState (buttons with the active view highlighted, prompt, help...).
    void Draw(const HUDState& state, int fbWidth, int fbHeight);

    void ShowMessage(const std::string& text, float seconds = 2.0f);  // toast: "Backstage", "HORROR ON"
    void Update(float dt);                                            // counts the toast down

    // ---- drawing helpers ----
    void  BeginUI(int fbWidth, int fbHeight);  // 2D state: no depth test, blending, pixel projection
    void  EndUI();                             // restores the 3D state
    void  DrawRect(float x, float y, float w, float h, const glm::vec4& color);
    // (Not called DrawText: <windows.h> has a DrawText macro that would rename it.)
    void  DrawString(const std::string& text, float x, float y, float scale, const glm::vec4& color);
    float TextWidth(const std::string& text, float scale) const;

    std::vector<UIButton>&    Buttons() { return m_buttons; }
    const std::string&        Message() const { return m_message; }
    bool                      HasMessage() const { return m_messageTimer > 0.0f; }

private:
    Shader                m_shader;
    TextRenderer          m_text;
    unsigned int          m_quadVAO = 0;
    unsigned int          m_quadVBO = 0;
    std::vector<UIButton> m_buttons;
    std::string           m_message;
    float                 m_messageTimer = 0.0f;
};
