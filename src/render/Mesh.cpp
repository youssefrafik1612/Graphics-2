#include "render/Mesh.h"

#include "core/GL.h"
#include "render/Shader.h"
#include "render/Texture.h"

#include <cstddef>
#include <utility>

Mesh::Mesh(std::vector<Vertex> verts, std::vector<unsigned int> inds,
           std::vector<MeshTexture> texs, const glm::vec3& color)
    : vertices(std::move(verts)), indices(std::move(inds)), textures(std::move(texs)), baseColor(color)
{
    SetupMesh();
}

bool Mesh::HasDiffuseTexture() const
{
    for (const MeshTexture& t : textures)
        if (t.type == "texture_diffuse" && t.id != 0) return true;
    return false;
}

void Mesh::Draw(const Shader& shader, unsigned int overrideDiffuse) const
{
    unsigned int diffuse = 0;
    unsigned int specular = 0;
    for (const MeshTexture& t : textures)
    {
        if (t.type == "texture_diffuse" && !diffuse) diffuse = t.id;
        else if (t.type == "texture_specular" && !specular) specular = t.id;
    }
    if (overrideDiffuse) diffuse = overrideDiffuse;

    // With a real texture the colour comes from it; without one, show the material colour.
    shader.setVec3("material.baseColor", diffuse ? glm::vec3(1.0f) : baseColor);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, diffuse ? diffuse : Texture::White());
    shader.setInt("material.diffuse", 0);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, specular ? specular : Texture::DefaultSpecular());
    shader.setInt("material.specular", 1);

    glActiveTexture(GL_TEXTURE0);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}

void Mesh::Release()
{
    if (EBO) glDeleteBuffers(1, &EBO);
    if (VBO) glDeleteBuffers(1, &VBO);
    if (VAO) glDeleteVertexArrays(1, &VAO);
    VAO = VBO = EBO = 0;
}

void Mesh::SetupMesh()
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(vertices.size() * sizeof(Vertex)),
                 vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(indices.size() * sizeof(unsigned int)),
                 indices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, Position)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, Normal)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, TexCoords)));

    glBindVertexArray(0);
}
