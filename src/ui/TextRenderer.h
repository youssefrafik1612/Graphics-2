#pragma once
// =====================================================================
//  TextRenderer.h  -  ASCII text with stb_easy_font (src/vendor):
//  a built-in vector font, so no font files are needed.
//  Coordinates are framebuffer pixels, origin top-left, y grows down.
//  Owner: WP2 (Interactions & HUD)
// =====================================================================
#include <glm/glm.hpp>
#include <string>
#include <vector>

class Shader;

class TextRenderer
{
public:
    bool Init();
    void Release();

    // Top-left corner at (x, y). scale 1 = about 7 px tall, 2 = 14 px, 3 = 21 px.
    // `uiShader` must already be in use with its projection set (HUD::BeginUI does that).
    void Draw(const Shader& uiShader, const std::string& text, float x, float y,
              float scale, const glm::vec4& color);

    float MeasureWidth(const std::string& text, float scale) const;
    float MeasureHeight(const std::string& text, float scale) const;

private:
    unsigned int       m_vao = 0;
    unsigned int       m_vbo = 0;
    std::vector<char>  m_quadBuffer;  // stb_easy_font output (quads)
    std::vector<float> m_vertices;    // triangles we upload (x, y per vertex)
};
