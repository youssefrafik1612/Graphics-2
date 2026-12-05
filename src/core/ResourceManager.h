#pragma once
// =====================================================================
//  ResourceManager.h  -  loads every model / texture ONCE and owns it.
//  Paths are project-relative, e.g. "assets/models/bigtop/circus_ball/circus_ball.glb".
//
//  Missing file?  You get a magenta checker cube / checker texture and
//  a console warning, so the scene still runs while models are being
//  collected. SceneManager::ValidateRequirements lists all of them.
//  Owner: WP1 (Player, Camera & Core)
// =====================================================================
#include "render/Model.h"

#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>

class ResourceManager
{
public:
    ResourceManager() = default;
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;

    // Cached model. Never returns nullptr: missing files give the fallback cube.
    // keepParts: keep the model's named parts separate (see Model::Load), the first time it loads.
    Model* GetModel(const std::string& path, bool keepParts = false);

    // Cached texture (mipmaps, GL_REPEAT). Missing files give the checker texture.
    unsigned int GetTexture(const std::string& path);

    // A generated model owned by the manager (ground planes, walls...). `name` must be unique.
    Model* AddGeneratedModel(const std::string& name, std::unique_ptr<Model> model);

    // Placeholder used for missing model files.
    Model* GetFallbackCube();

    // Frees every GPU resource. Call before the window / GL context is destroyed.
    void ReleaseAll();

private:
    std::unordered_map<std::string, std::unique_ptr<Model>> m_models;
    std::unordered_map<std::string, unsigned int>           m_textures;
    std::unordered_set<std::string>                         m_missingTextures;  // warned once
    std::unique_ptr<Model>                                  m_fallbackCube;
};
