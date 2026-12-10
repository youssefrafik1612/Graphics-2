#pragma once

#include "scene/Scene.h"

#include <memory>
#include <vector>

class ResourceManager;

class SceneManager
{
public:
    void Add(std::unique_ptr<Scene> scene);
    void LoadAll(ResourceManager& resources);

    bool SwitchTo(int index);

    Scene&       Current();
    const Scene& Current() const;
    Scene&       Get(int index);
    int          CurrentIndex() const { return m_current; }
    int          Count() const { return static_cast<int>(m_scenes.size()); }

    bool ValidateRequirements() const;

private:
    std::vector<std::unique_ptr<Scene>> m_scenes;
    int m_current = 0;
};
