#pragma once
// =====================================================================
//  Mesh.h  -  one drawable piece of geometry (VAO/VBO/EBO + textures).
//  Same idea as the lab's mesh.h. A Model is a list of Meshes.
//  Owner: WP1 (Player, Camera & Core)
//
//  Shader contract (shaders/scene.frag):
//    material.diffuse   -> texture unit 0
//    material.specular  -> texture unit 1
//    material.baseColor -> material colour (only used when there is no diffuse map)
// =====================================================================
#include <glm/glm.hpp>
#include <string>
#include <vector>

class Shader;

// Field order IS the GPU vertex layout: location 0 = Position, 1 = Normal, 2 = TexCoords.
struct Vertex
{
    glm::vec3 Position{0.0f};
    glm::vec3 Normal{0.0f, 1.0f, 0.0f};
    glm::vec2 TexCoords{0.0f};
};

struct MeshTexture
{
    unsigned int id = 0;
    std::string  type;  // "texture_diffuse" or "texture_specular"
    std::string  path;  // where it came from (used to avoid loading twice)
};

class Mesh
{
public:
    std::vector<Vertex>       vertices;
    std::vector<unsigned int> indices;
    std::vector<MeshTexture>  textures;
    glm::vec3                 baseColor{1.0f};
    std::string               name;   // part name from the file, e.g. "old-wardrobe_door_left"
    unsigned int              VAO = 0;

    Mesh() = default;
    Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices,
         std::vector<MeshTexture> textures, const glm::vec3& baseColor = glm::vec3(1.0f));

    // overrideDiffuse != 0 replaces this mesh's diffuse map (used to texture untextured models).
    void Draw(const Shader& shader, unsigned int overrideDiffuse = 0) const;

    bool HasDiffuseTexture() const;
    void Release();  // frees the GPU buffers (call before the GL context dies)

private:
    unsigned int VBO = 0;
    unsigned int EBO = 0;
    void SetupMesh();
};
