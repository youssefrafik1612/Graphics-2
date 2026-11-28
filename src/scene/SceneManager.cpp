#include "scene/SceneManager.h"

#include "core/ResourceManager.h"
#include "interaction/Animation.h"
#include "interaction/Interactable.h"
#include "render/Model.h"

#include <iostream>
#include <map>
#include <set>
#include <string>

void SceneManager::Add(std::unique_ptr<Scene> scene)
{
    m_scenes.push_back(std::move(scene));
}

void SceneManager::LoadAll(ResourceManager& resources)
{
    for (auto& scene : m_scenes)
    {
        scene->Load(resources);
        std::cout << "[Scenes] loaded \"" << scene->GetName() << "\" (" << scene->Objects().size() << " objects)\n";
    }
    if (!m_scenes.empty()) m_scenes[m_current]->OnEnter();
}

bool SceneManager::SwitchTo(int index)
{
    if (index < 0 || index >= Count() || index == m_current) return false;
    m_scenes[m_current]->OnExit();
    m_current = index;
    m_scenes[m_current]->OnEnter();
    return true;
}

Scene&       SceneManager::Current()       { return *m_scenes[m_current]; }
const Scene& SceneManager::Current() const { return *m_scenes[m_current]; }
Scene&       SceneManager::Get(int index)  { return *m_scenes[index]; }

bool SceneManager::ValidateRequirements() const
{
    bool allOk = true;
    auto check = [&allOk](bool ok, const std::string& text) {
        std::cout << (ok ? "  [ OK ] " : "  [FAIL] ") << text << "\n";
        if (!ok) allOk = false;
    };

    std::cout << "\n========== Project 2 requirement check ==========\n";
    std::map<std::string, std::vector<std::string>> fileUsers;  // model file -> "scene/object"

    for (const auto& scene : m_scenes)
    {
        std::cout << "Scene \"" << scene->GetName() << "\"\n";
        int imported = 0, missing = 0, untextured = 0;
        for (const auto& obj : scene->Objects())
        {
            if (!obj->countsAsImportedModel || !obj->model) continue;
            ++imported;
            fileUsers[obj->model->path].push_back(scene->GetName() + " / " + obj->name);
            if (obj->model->IsFallback())
            {
                ++missing;
                std::cout << "         missing file: " << obj->model->path << " (" << obj->name << ")\n";
            }
            else if (!obj->model->HasAllDiffuseTextures() && obj->overrideTexture == 0)
            {
                ++untextured;
                std::cout << "         no texture:   " << obj->name << " -> set overrideTexture\n";
            }
        }
        check(imported >= 8, "imported models: " + std::to_string(imported) + " (need >= 8)");
        check(missing == 0, "model files found (" + std::to_string(missing) + " missing)");
        check(untextured == 0, "every imported model is textured (" + std::to_string(untextured) + " without)");

        const std::vector<SceneObject*> inter = scene->GetInteractables();
        std::set<int> animTypes;
        for (SceneObject* o : inter)
        {
            if (Animation* anim = o->GetInteractable()->GetAnimation())
            {
                std::vector<AnimationType> types;
                anim->CollectTypes(types);
                for (AnimationType t : types) animTypes.insert(static_cast<int>(t));
            }
        }
        check(inter.size() >= 4, "interactable objects: " + std::to_string(inter.size()) + " (need 4)");
        check(animTypes.size() >= 2, "different animation types: " + std::to_string(animTypes.size()) + " (need several)");
        check(scene->Lights().HasAllThreeTypes(), "directional + point + spot light");
    }

    int reused = 0;
    for (const auto& kv : fileUsers)
    {
        if (kv.second.size() < 2) continue;
        ++reused;
        std::cout << "         model used " << kv.second.size() << " times: " << kv.first << "\n";
    }
    check(reused == 0, "no model file is used twice (between or within scenes)");
    std::cout << "=================================================\n\n";
    return allOk;
}
