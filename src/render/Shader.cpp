#include "render/Shader.h"

#include "core/GL.h"
#include "core/Paths.h"

#include <fstream>
#include <iostream>
#include <sstream>

namespace
{
    bool ReadTextFile(const std::string& path, std::string& out)
    {
        std::ifstream file(path, std::ios::in | std::ios::binary);
        if (!file) return false;
        std::stringstream ss;
        ss << file.rdbuf();
        out = ss.str();
        return true;
    }
}

Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath)
{
    Load(vertexPath, fragmentPath);
}

bool Shader::Load(const std::string& vertexPath, const std::string& fragmentPath)
{
    Release();

    const std::string vFile = Paths::Resolve(vertexPath);
    const std::string fFile = Paths::Resolve(fragmentPath);
    std::string vCode, fCode;
    if (!ReadTextFile(vFile, vCode)) { std::cerr << "[Shader] cannot read " << vFile << "\n"; return false; }
    if (!ReadTextFile(fFile, fCode)) { std::cerr << "[Shader] cannot read " << fFile << "\n"; return false; }

    const char* vSrc = vCode.c_str();
    const char* fSrc = fCode.c_str();

    const unsigned int vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vSrc, nullptr);
    glCompileShader(vertex);
    const bool vOk = CheckCompileErrors(vertex, "VERTEX", vertexPath);

    const unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fSrc, nullptr);
    glCompileShader(fragment);
    const bool fOk = CheckCompileErrors(fragment, "FRAGMENT", fragmentPath);

    unsigned int program = 0;
    bool linked = false;
    if (vOk && fOk)
    {
        program = glCreateProgram();
        glAttachShader(program, vertex);
        glAttachShader(program, fragment);
        glLinkProgram(program);
        linked = CheckCompileErrors(program, "PROGRAM", vertexPath + " + " + fragmentPath);
    }
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    if (!linked)
    {
        if (program) glDeleteProgram(program);
        return false;
    }
    ID = program;
    return true;
}

void Shader::Release()
{
    if (ID) glDeleteProgram(ID);
    ID = 0;
    m_locations.clear();
}

void Shader::use() const { glUseProgram(ID); }

int Shader::Location(const std::string& name) const
{
    auto it = m_locations.find(name);
    if (it != m_locations.end()) return it->second;
    const int loc = glGetUniformLocation(ID, name.c_str());  // -1 if unused: glUniform* ignores -1
    m_locations.emplace(name, loc);
    return loc;
}

void Shader::setBool (const std::string& n, bool v) const               { glUniform1i(Location(n), v ? 1 : 0); }
void Shader::setInt  (const std::string& n, int v) const                { glUniform1i(Location(n), v); }
void Shader::setFloat(const std::string& n, float v) const              { glUniform1f(Location(n), v); }
void Shader::setVec2 (const std::string& n, const glm::vec2& v) const   { glUniform2fv(Location(n), 1, &v[0]); }
void Shader::setVec2 (const std::string& n, float x, float y) const     { glUniform2f(Location(n), x, y); }
void Shader::setVec3 (const std::string& n, const glm::vec3& v) const   { glUniform3fv(Location(n), 1, &v[0]); }
void Shader::setVec3 (const std::string& n, float x, float y, float z) const { glUniform3f(Location(n), x, y, z); }
void Shader::setVec4 (const std::string& n, const glm::vec4& v) const   { glUniform4fv(Location(n), 1, &v[0]); }
void Shader::setVec4 (const std::string& n, float x, float y, float z, float w) const { glUniform4f(Location(n), x, y, z, w); }
void Shader::setMat3 (const std::string& n, const glm::mat3& m) const   { glUniformMatrix3fv(Location(n), 1, GL_FALSE, &m[0][0]); }
void Shader::setMat4 (const std::string& n, const glm::mat4& m) const   { glUniformMatrix4fv(Location(n), 1, GL_FALSE, &m[0][0]); }

bool Shader::CheckCompileErrors(unsigned int object, const std::string& type, const std::string& file)
{
    GLint success = 0;
    GLchar infoLog[2048];
    if (type != "PROGRAM")
    {
        glGetShaderiv(object, GL_COMPILE_STATUS, &success);
        if (!success)
        {
            glGetShaderInfoLog(object, sizeof(infoLog), nullptr, infoLog);
            std::cerr << "[Shader] " << type << " compile error in " << file << ":\n" << infoLog << "\n";
        }
    }
    else
    {
        glGetProgramiv(object, GL_LINK_STATUS, &success);
        if (!success)
        {
            glGetProgramInfoLog(object, sizeof(infoLog), nullptr, infoLog);
            std::cerr << "[Shader] link error (" << file << "):\n" << infoLog << "\n";
        }
    }
    return success != 0;
}
