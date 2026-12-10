#pragma once

#include <glm/glm.hpp>
#include <string>
#include <vector>

class Shader;

struct Vertex
{
    glm::vec3 Position{0.0f};
    glm::vec3 Normal{0.0f, 1.0f, 0.0f};
    glm::vec2 TexCoords{0.0f};
};

struct MeshTexture
{
    unsigned int id = 0;
    std::string  type;
    std::string  path;
};

class Mesh
{
public:
    std::vector<Vertex>       vertices;
    std::vector<unsigned int> indices;
    std::vector<MeshTexture>  textures;
    glm::vec3                 baseColor{1.0f};
    std::string               name;
    unsigned int              VAO = 0;

    Mesh() = default;
    Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices,
         std::vector<MeshTexture> textures, const glm::vec3& baseColor = glm::vec3(1.0f));

    void Draw(const Shader& shader, unsigned int overrideDiffuse = 0) const;

    bool HasDiffuseTexture() const;
    void Release();

private:
    unsigned int VBO = 0;
    unsigned int EBO = 0;
    void SetupMesh();
};
