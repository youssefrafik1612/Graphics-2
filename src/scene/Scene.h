#pragma once

#include "camera/CameraTypes.h"
#include "lighting/LightManager.h"
#include "scene/Bounds.h"
#include "scene/SceneObject.h"

#include <glm/glm.hpp>
#include <memory>
#include <string>
#include <vector>

class ResourceManager;
class Shader;

class Scene
{
public:
    virtual ~Scene() = default;

    virtual void Load(ResourceManager& resources) = 0;

    virtual void Update(float dt, float timeSeconds);

    virtual void OnEnter();
    virtual void OnExit();

    void Draw(const Shader& shader, ViewMode view) const;

    SceneObject& AddObject(const std::string& name, Model* model);

    SceneObject& AddGround(ResourceManager& res, const std::string& texturePath,
                           float metresPerTile = 2.0f, float extra = 1.0f);

    SceneObject& AddBox(ResourceManager& res, const std::string& name, const glm::vec3& size,
                        const glm::vec3& centre, const std::string& texturePath, float metresPerTile = 2.0f);

    void AddRoomShell(ResourceManager& res, const std::string& wallTexture,
                      const std::string& ceilingTexture, float wallThickness = 0.2f);

    const std::string& GetName() const { return m_name; }
    const Bounds&      GetBounds() const { return m_bounds; }
    glm::vec3          GetSpawnPosition() const { return m_spawnPosition; }
    float              GetSpawnYaw() const { return m_spawnYawDeg; }
    glm::vec3          GetFogColor() const { return m_fogColor; }
    float              GetFogDensity() const { return m_fogDensity; }
    glm::vec3          GetClearColor() const { return m_fogColor; }
    const std::string& GetMusicPath() const { return m_musicPath; }

    LightManager&       Lights() { return m_lights; }
    const LightManager& Lights() const { return m_lights; }

    std::vector<std::unique_ptr<SceneObject>>&       Objects() { return m_objects; }
    const std::vector<std::unique_ptr<SceneObject>>& Objects() const { return m_objects; }
    SceneObject*               FindObject(const std::string& name) const;
    std::vector<SceneObject*>  GetInteractables() const;

    bool CollidesWithObjects(const glm::vec3& position, float radius) const;

    void ResetAllAnimations();

protected:
    std::string  m_name = "Unnamed scene";
    Bounds       m_bounds;
    glm::vec3    m_spawnPosition{0.0f};
    float        m_spawnYawDeg = -90.0f;
    glm::vec3    m_fogColor{0.02f, 0.02f, 0.03f};
    float        m_fogDensity = 0.0f;
    std::string  m_musicPath;
    LightManager m_lights;
    std::vector<std::unique_ptr<SceneObject>> m_objects;
};
