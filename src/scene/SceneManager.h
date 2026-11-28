#pragma once
// =====================================================================
//  SceneManager.h  -  owns both scenes and which one is active.
//  Spec: switch with a keypress, any time, any order, no restart.
//  Owner: WP1 (Player, Camera & Core)
// =====================================================================
#include "scene/Scene.h"

#include <memory>
#include <vector>

class ResourceManager;

class SceneManager
{
public:
    void Add(std::unique_ptr<Scene> scene);
    void LoadAll(ResourceManager& resources);  // calls Load() on every scene once

    // Makes scene `index` current (calls OnExit / OnEnter). False if invalid or already current.
    bool SwitchTo(int index);

    Scene&       Current();
    const Scene& Current() const;
    Scene&       Get(int index);
    int          CurrentIndex() const { return m_current; }
    int          Count() const { return static_cast<int>(m_scenes.size()); }

    // Prints a checklist of the spec's scene rules to the console:
    //  - >= 8 imported models per scene, no model file used twice anywhere
    //  - textures on every imported model, model files actually found
    //  - 4 interactables, with at least 2 different animation types
    //  - directional + point + spot light in every scene
    // Returns true if everything passes.
    bool ValidateRequirements() const;

private:
    std::vector<std::unique_ptr<Scene>> m_scenes;
    int m_current = 0;
};
