#include "core/ResourceManager.h"

#include "core/Paths.h"
#include "render/Primitives.h"
#include "render/Texture.h"

#include <iostream>
#include <vector>

Model* ResourceManager::GetModel(const std::string& path, bool keepParts)
{
    auto it = m_models.find(path);
    if (it != m_models.end()) return it->second.get();

    std::unique_ptr<Model> model(new Model());
    bool ok = false;
    if (Paths::Exists(path))
        ok = model->Load(path, keepParts);
    else
        std::cerr << "[Resources] model file missing: " << path << "  (using a placeholder cube)\n";

    if (!ok)
    {
        // Each missing path gets its own placeholder Model so the duplicate check
        // (one file per object) still works and the path is remembered.
        model->Release();
        std::vector<Mesh> meshes;
        meshes.push_back(Primitives::CreateBox(glm::vec3(1.0f), Texture::Checker(), 0.0f));
        model = Model::FromMeshes(std::move(meshes), path);
        model->MarkAsFallback();
    }
    Model* raw = model.get();
    m_models.emplace(path, std::move(model));
    return raw;
}

unsigned int ResourceManager::GetTexture(const std::string& path)
{
    auto it = m_textures.find(path);
    if (it != m_textures.end()) return it->second;

    if (m_missingTextures.count(path)) return Texture::Checker();  // already reported

    unsigned int id = 0;
    if (Paths::Exists(path))
        id = Texture::LoadFromFile(Paths::Resolve(path));
    else
        std::cerr << "[Resources] texture file missing: " << path << "  (using the checker texture)\n";

    if (!id)
    {
        m_missingTextures.insert(path);
        return Texture::Checker();
    }
    m_textures.emplace(path, id);
    return id;
}

Model* ResourceManager::AddGeneratedModel(const std::string& name, std::unique_ptr<Model> model)
{
    auto it = m_models.find(name);
    if (it != m_models.end())
    {
        std::cerr << "[Resources] generated model name already used: " << name << "\n";
        model->Release();
        return it->second.get();
    }
    Model* raw = model.get();
    m_models.emplace(name, std::move(model));
    return raw;
}

Model* ResourceManager::GetFallbackCube()
{
    if (!m_fallbackCube)
    {
        std::vector<Mesh> meshes;
        meshes.push_back(Primitives::CreateBox(glm::vec3(1.0f), Texture::Checker(), 0.0f));
        m_fallbackCube = Model::FromMeshes(std::move(meshes), "<fallback cube>");
        m_fallbackCube->MarkAsFallback();
    }
    return m_fallbackCube.get();
}

void ResourceManager::ReleaseAll()
{
    for (auto& kv : m_models) kv.second->Release();
    m_models.clear();
    for (auto& kv : m_textures) Texture::Delete(kv.second);
    m_textures.clear();
    m_missingTextures.clear();
    if (m_fallbackCube) m_fallbackCube->Release();
    m_fallbackCube.reset();
    Texture::ReleaseDefaults();
}
