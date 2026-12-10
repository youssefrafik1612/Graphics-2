#pragma once

#include <glm/glm.hpp>
#include <string>
#include <unordered_map>

class Shader
{
public:
    unsigned int ID = 0;

    Shader() = default;
    Shader(const std::string& vertexPath, const std::string& fragmentPath);

    bool Load(const std::string& vertexPath, const std::string& fragmentPath);
    bool IsValid() const { return ID != 0; }
    void Release();

    void use() const;

    void setBool (const std::string& name, bool value) const;
    void setInt  (const std::string& name, int value) const;
    void setFloat(const std::string& name, float value) const;
    void setVec2 (const std::string& name, const glm::vec2& value) const;
    void setVec2 (const std::string& name, float x, float y) const;
    void setVec3 (const std::string& name, const glm::vec3& value) const;
    void setVec3 (const std::string& name, float x, float y, float z) const;
    void setVec4 (const std::string& name, const glm::vec4& value) const;
    void setVec4 (const std::string& name, float x, float y, float z, float w) const;
    void setMat3 (const std::string& name, const glm::mat3& mat) const;
    void setMat4 (const std::string& name, const glm::mat4& mat) const;

private:
    int  Location(const std::string& name) const;
    static bool CheckCompileErrors(unsigned int object, const std::string& type, const std::string& file);

    mutable std::unordered_map<std::string, int> m_locations;
};
