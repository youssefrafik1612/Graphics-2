#pragma once

#include "camera/CameraTypes.h"
#include "render/Shader.h"
#include "ui/TextRenderer.h"
#include "ui/UIButton.h"

#include <glm/glm.hpp>
#include <string>
#include <vector>

class Input;

struct HUDState
{
    std::string sceneName;
    ViewMode    viewMode = ViewMode::FirstPerson;
    bool        horrorOn = false;
    std::string prompt;
    bool        showHelp = false;
    float       fps = 0.0f;
};

class HUD
{
public:
    bool Init();
    void Release();

    void Layout(int fbWidth, int fbHeight);

    HUDAction HandleMouse(const Input& input);

    void Draw(const HUDState& state, int fbWidth, int fbHeight);

    void ShowMessage(const std::string& text, float seconds = 2.0f);
    void Update(float dt);

    void  BeginUI(int fbWidth, int fbHeight);
    void  EndUI();
    void  DrawRect(float x, float y, float w, float h, const glm::vec4& color);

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
