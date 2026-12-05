#pragma once
// =====================================================================
//  Model.h  -  loads .obj / .fbx / .gltf / .glb / .dae ... with Assimp.
//  Based on the lab's model.h, plus:
//   * node transforms are baked in (multi-part FBX/GLB models line up)
//   * embedded textures (.glb / .fbx) and broken absolute texture paths
//   * bounding box (so SceneObject::FitToHeight can auto-scale)
//  Load models through ResourceManager::GetModel (loads each file once).
//  Owner: WP1 (Player, Camera & Core)
// =====================================================================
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
    std::string       path;       // as requested, e.g. "assets/models/bigtop/circus_ball/circus_ball.glb"
    std::string       directory;  // folder of the file (textures are searched here)

    Model() = default;
    explicit Model(const std::string& projectRelativePath);  // loads immediately
    Model(const Model&) = delete;
    Model& operator=(const Model&) = delete;

    // Returns false (and prints why) if Assimp could not read the file.
    // keepParts = keep every named part separate (e.g. a wardrobe's doors), so a
    // SceneObject can draw / animate one part on its own (SceneObject::onlyPart).
    bool Load(const std::string& projectRelativePath, bool keepParts = false);

    // Wraps already-built meshes (primitives, fallback cube) as a Model.
    static std::unique_ptr<Model> FromMeshes(std::vector<Mesh> meshes, const std::string& name);

    // onlyPart / hidePart: draw only the meshes whose name contains onlyPart, and skip
    // those whose name contains hidePart ("" = no filter).
    void Draw(const Shader& shader, unsigned int overrideDiffuse = 0,
              const std::string& onlyPart = "", const std::string& hidePart = "") const;

    // For one-piece models: moves every triangle above height `y` (model units) into a new
    // part called `upperName` (e.g. cut off a statue's head so it can move on its own).
    // Does nothing if a part with that name already exists.
    void SplitByHeight(float y, const std::string& upperName);

    // Bounds of the meshes whose name contains `part` (model units). False if none match.
    bool PartBounds(const std::string& part, glm::vec3& outMin, glm::vec3& outMax) const;
    void Release();

    bool   IsLoaded() const   { return m_loaded; }
    bool   IsFallback() const { return m_fallback; }  // true = file was missing, this is a placeholder cube
    void   MarkAsFallback()   { m_fallback = true; }
    bool   HasAllDiffuseTextures() const;              // false = some part would be a flat colour (spec!)
    size_t VertexCount() const;

    // Axis-aligned bounds in the model's own units.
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

    std::vector<MeshTexture> m_texturesLoaded;  // cache: same image used by several meshes
    glm::vec3 m_min{0.0f};
    glm::vec3 m_max{0.0f};
    bool m_loaded = false;
    bool m_fallback = false;
};
