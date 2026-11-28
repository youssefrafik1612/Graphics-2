#include "ui/TextRenderer.h"

#include "core/GL.h"
#include "render/Shader.h"

#include <cstring>

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include <stb_easy_font.h>
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif

bool TextRenderer::Init()
{
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), nullptr);
    glBindVertexArray(0);
    return m_vao != 0 && m_vbo != 0;
}

void TextRenderer::Release()
{
    if (m_vbo) glDeleteBuffers(1, &m_vbo);
    if (m_vao) glDeleteVertexArrays(1, &m_vao);
    m_vbo = m_vao = 0;
}

void TextRenderer::Draw(const Shader& uiShader, const std::string& text, float x, float y,
                        float scale, const glm::vec4& color)
{
    if (text.empty() || !m_vao) return;

    // stb_easy_font needs a writable string and writes 4 vertices (16 bytes each) per quad.
    std::string writable = text;
    m_quadBuffer.resize(text.size() * 400 + 64);
    const int quads = stb_easy_font_print(0.0f, 0.0f, &writable[0], nullptr,
                                          m_quadBuffer.data(), static_cast<int>(m_quadBuffer.size()));

    m_vertices.clear();
    m_vertices.reserve(static_cast<size_t>(quads) * 12);
    for (int q = 0; q < quads; ++q)
    {
        float corner[4][2];
        for (int k = 0; k < 4; ++k)
        {
            const char* v = m_quadBuffer.data() + q * 64 + k * 16;  // x, y, z, colour
            std::memcpy(&corner[k][0], v, sizeof(float));
            std::memcpy(&corner[k][1], v + 4, sizeof(float));
        }
        const int order[6] = { 0, 1, 2, 0, 2, 3 };  // quad -> two triangles
        for (int i : order)
        {
            m_vertices.push_back(corner[i][0]);
            m_vertices.push_back(corner[i][1]);
        }
    }

    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(m_vertices.size() * sizeof(float)),
                 m_vertices.data(), GL_DYNAMIC_DRAW);

    uiShader.setVec2("offset", x, y);
    uiShader.setVec2("scale", scale, scale);
    uiShader.setVec4("color", color);
    uiShader.setBool("useTexture", false);
    glDrawArrays(GL_TRIANGLES, 0, quads * 6);
    glBindVertexArray(0);
}

float TextRenderer::MeasureWidth(const std::string& text, float scale) const
{
    std::string writable = text;
    return writable.empty() ? 0.0f : static_cast<float>(stb_easy_font_width(&writable[0])) * scale;
}

float TextRenderer::MeasureHeight(const std::string& text, float scale) const
{
    std::string writable = text;
    return writable.empty() ? 0.0f : static_cast<float>(stb_easy_font_height(&writable[0])) * scale;
}
