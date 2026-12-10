#pragma once

#include "render/Mesh.h"

#include <glm/glm.hpp>
#include <memory>
#include <string>
#include <vector>

struct aiNode;
struct aiScene;
struct aiMesh;
struct aiMaterial;

class Model
{
public:
    std::vector<Mesh> meshes;
    std::string       path;
    std::string       directory;

    Model() = default;
    explicit Model(const std::string& projectRelativePath);
    Model(const Model&) = delete;
    Model& operator=(const Model&) = delete;

    bool Load(const std::string& projectRelativePath, bool keepParts = false);

    static std::unique_ptr<Model> FromMeshes(std::vector<Mesh> meshes, const std::string& name);

    void Draw(const Shader& shader, unsigned int overrideDiffuse = 0,
              const std::string& onlyPart = "", const std::string& hidePart = "") const;

    void SplitByHeight(float y, const std::string& upperName);

    bool PartBounds(const std::string& part, glm::vec3& outMin, glm::vec3& outMax) const;
    void Release();

    bool   IsLoaded() const   { return m_loaded; }
    bool   IsFallback() const { return m_fallback; }
    void   MarkAsFallback()   { m_fallback = true; }
    bool   HasAllDiffuseTextures() const;
    size_t VertexCount() const;

    const glm::vec3& BoundsMin() const { return m_min; }
    const glm::vec3& BoundsMax() const { return m_max; }
    glm::vec3        BoundsCenter() const { return (m_min + m_max) * 0.5f; }
    glm::vec3        BoundsSize() const   { return m_max - m_min; }

private:
    void ProcessNode(aiNode* node, const aiScene* scene);
    Mesh ProcessMesh(aiMesh* mesh, const aiScene* scene);
    std::vector<MeshTexture> LoadMaterialTextures(aiMaterial* material, int textureType,
                                                  const std::string& typeName, const aiScene* scene);
    unsigned int LoadTexture(const std::string& texturePath, const aiScene* scene) const;
    void ComputeBounds();

    std::vector<MeshTexture> m_texturesLoaded;
    glm::vec3 m_min{0.0f};
    glm::vec3 m_max{0.0f};
    bool m_loaded = false;
    bool m_fallback = false;
};
