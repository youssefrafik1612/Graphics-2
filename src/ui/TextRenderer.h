#pragma once

#include <glm/glm.hpp>
#include <string>
#include <vector>

class Shader;

class TextRenderer
{
public:
    bool Init();
    void Release();

    void Draw(const Shader& uiShader, const std::string& text, float x, float y,
              float scale, const glm::vec4& color);

    float MeasureWidth(const std::string& text, float scale) const;
    float MeasureHeight(const std::string& text, float scale) const;

private:
    unsigned int       m_vao = 0;
    unsigned int       m_vbo = 0;
    std::vector<char>  m_quadBuffer;
    std::vector<float> m_vertices;
};
