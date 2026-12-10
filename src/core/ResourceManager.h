#pragma once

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

    Model* GetModel(const std::string& path, bool keepParts = false);

    unsigned int GetTexture(const std::string& path);

    Model* AddGeneratedModel(const std::string& name, std::unique_ptr<Model> model);

    Model* GetFallbackCube();

    void ReleaseAll();

private:
    std::unordered_map<std::string, std::unique_ptr<Model>> m_models;
    std::unordered_map<std::string, unsigned int>           m_textures;
    std::unordered_set<std::string>                         m_missingTextures;
    std::unique_ptr<Model>                                  m_fallbackCube;
};
