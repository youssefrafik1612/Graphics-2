#include "scene/Scene.h"

#include "core/MathUtils.h"
#include "core/ResourceManager.h"
#include "interaction/Interactable.h"
#include "render/Model.h"
#include "render/Primitives.h"
#include "render/Shader.h"

#include <vector>

void Scene::Update(float dt, float timeSeconds)
{
    (void)dt;
    (void)timeSeconds;
}

void Scene::OnEnter() {}
void Scene::OnExit() {}

void Scene::Draw(const Shader& shader, ViewMode view) const
{
    for (const auto& obj : m_objects)
        if (!obj->IsHiddenIn(view))
            obj->Draw(shader);
}

SceneObject& Scene::AddObject(const std::string& name, Model* model)
{
    m_objects.push_back(std::unique_ptr<SceneObject>(new SceneObject(name, model)));
    return *m_objects.back();
}

SceneObject& Scene::AddGround(ResourceManager& res, const std::string& texturePath, float metresPerTile, float extra)
{
    const glm::vec3 size = m_bounds.Size();
    const unsigned int tex = res.GetTexture(texturePath);
    std::vector<Mesh> meshes;
    meshes.push_back(Primitives::CreatePlane(size.x + 2.0f * extra, size.z + 2.0f * extra, metresPerTile, tex));
    Model* model = res.AddGeneratedModel("<generated>/" + m_name + "/ground",
                                         Model::FromMeshes(std::move(meshes), m_name + " ground"));

    SceneObject& ground = AddObject("Ground", model);
    const glm::vec3 c = m_bounds.Center();
    ground.transform.position = glm::vec3(c.x, 0.0f, c.z);
    ground.countsAsImportedModel = false;
    ground.shininess = 8.0f;
    return ground;
}

SceneObject& Scene::AddBox(ResourceManager& res, const std::string& name, const glm::vec3& size,
                           const glm::vec3& centre, const std::string& texturePath, float metresPerTile)
{
    const unsigned int tex = res.GetTexture(texturePath);
    std::vector<Mesh> meshes;
    meshes.push_back(Primitives::CreateBox(size, tex, metresPerTile));
    Model* model = res.AddGeneratedModel("<generated>/" + m_name + "/" + name,
                                         Model::FromMeshes(std::move(meshes), m_name + " " + name));
    SceneObject& box = AddObject(name, model);
    box.transform.position = centre;
    box.countsAsImportedModel = false;
    box.shininess = 8.0f;
    return box;
}

void Scene::AddRoomShell(ResourceManager& res, const std::string& wallTexture,
                         const std::string& ceilingTexture, float t)
{
    const Bounds& b = m_bounds;
    const glm::vec3 size = b.Size();
    const glm::vec3 c = b.Center();
    const float h = b.height;

    // Walls sit just OUTSIDE the walkable bounds.
    SceneObject& back  = AddBox(res, "Wall -Z", glm::vec3(size.x + 2 * t, h, t), glm::vec3(c.x, h * 0.5f, b.min.y - t * 0.5f), wallTexture);
    SceneObject& front = AddBox(res, "Wall +Z", glm::vec3(size.x + 2 * t, h, t), glm::vec3(c.x, h * 0.5f, b.max.y + t * 0.5f), wallTexture);
    SceneObject& left  = AddBox(res, "Wall -X", glm::vec3(t, h, size.z),         glm::vec3(b.min.x - t * 0.5f, h * 0.5f, c.z), wallTexture);
    SceneObject& right = AddBox(res, "Wall +X", glm::vec3(t, h, size.z),         glm::vec3(b.max.x + t * 0.5f, h * 0.5f, c.z), wallTexture);
    SceneObject& ceil  = AddBox(res, "Ceiling", glm::vec3(size.x + 2 * t, t, size.z + 2 * t), glm::vec3(c.x, h + t * 0.5f, c.z), ceilingTexture);
    (void)back;
    (void)left;

    ceil.HideInView(ViewMode::Top);      // Top view looks down through the ceiling
    front.HideInView(ViewMode::Front);   // Front view camera stands on the +Z side
    right.HideInView(ViewMode::Side);    // Side view camera stands on the +X side
}

SceneObject* Scene::FindObject(const std::string& name) const
{
    for (const auto& obj : m_objects)
        if (obj->name == name) return obj.get();
    return nullptr;
}

std::vector<SceneObject*> Scene::GetInteractables() const
{
    std::vector<SceneObject*> list;
    for (const auto& obj : m_objects)
        if (obj->IsInteractable()) list.push_back(obj.get());
    return list;
}

bool Scene::CollidesWithObjects(const glm::vec3& position, float radius) const
{
    for (const auto& obj : m_objects)
    {
        if (!obj->visible || obj->collisionRadius <= 0.0f) continue;
        if (MathUtils::DistanceXZ(position, obj->GetWorldCenter()) < radius + obj->collisionRadius)
            return true;
    }
    return false;
}

void Scene::ResetAllAnimations()
{
    for (const auto& obj : m_objects)
    {
        obj->interactionAnim.Reset();
        obj->horrorAnim.Reset();
        obj->highlight = 0.0f;
        if (Interactable* it = obj->GetInteractable())
            it->Reset(*obj);
    }
}
