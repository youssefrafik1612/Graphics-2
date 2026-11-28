#pragma once
// =====================================================================
//  Scene.h  -  one room / venue. BigTopScene and BackstageScene derive from it
//  and build everything in Load(): bounds, ground, walls, >= 8 imported
//  models, 4 interactables, lights.
//  Owner: WP1 (base class) / WP4 (the concrete scenes)
// =====================================================================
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

    // Build the room. Called once at startup (both scenes stay loaded,
    // so switching is instant). Call m_lights.CaptureBaseState() at the end.
    virtual void Load(ResourceManager& resources) = 0;

    // Scene-specific per-frame behaviour (a clock that always ticks...). Optional.
    virtual void Update(float dt, float timeSeconds);

    // Called by the Application when the player enters / leaves this scene.
    virtual void OnEnter();
    virtual void OnExit();

    // Draws every visible object (skips objects hidden in this view).
    void Draw(const Shader& shader, ViewMode view) const;

    // ---------- building helpers (use inside Load) ----------
    // Any model from ResourceManager::GetModel. Returns the object to configure.
    SceneObject& AddObject(const std::string& name, Model* model);
    // Textured floor covering the bounds (+ `extra` metres on every side). Set m_bounds first!
    SceneObject& AddGround(ResourceManager& res, const std::string& texturePath,
                           float metresPerTile = 2.0f, float extra = 1.0f);
    // A textured box (wall, ceiling, pillar...). Generated: not an imported model.
    SceneObject& AddBox(ResourceManager& res, const std::string& name, const glm::vec3& size,
                        const glm::vec3& centre, const std::string& texturePath, float metresPerTile = 2.0f);
    // 4 walls + ceiling around the bounds. Ceiling hidden in the Top view, the +Z wall in
    // the Front view and the +X wall in the Side view, so those views can see inside.
    void AddRoomShell(ResourceManager& res, const std::string& wallTexture,
                      const std::string& ceilingTexture, float wallThickness = 0.2f);

    // ---------- queries ----------
    const std::string& GetName() const { return m_name; }
    const Bounds&      GetBounds() const { return m_bounds; }
    glm::vec3          GetSpawnPosition() const { return m_spawnPosition; }
    float              GetSpawnYaw() const { return m_spawnYawDeg; }
    glm::vec3          GetFogColor() const { return m_fogColor; }
    float              GetFogDensity() const { return m_fogDensity; }
    glm::vec3          GetClearColor() const { return m_fogColor; }  // background = fog colour
    const std::string& GetMusicPath() const { return m_musicPath; }  // looping track, "" = none

    LightManager&       Lights() { return m_lights; }
    const LightManager& Lights() const { return m_lights; }

    std::vector<std::unique_ptr<SceneObject>>&       Objects() { return m_objects; }
    const std::vector<std::unique_ptr<SceneObject>>& Objects() const { return m_objects; }
    SceneObject*               FindObject(const std::string& name) const;
    std::vector<SceneObject*>  GetInteractables() const;

    // True if a circle at `position` with `radius` overlaps a solid object (collisionRadius > 0).
    bool CollidesWithObjects(const glm::vec3& position, float radius) const;

    // Every object back to its initial state (interaction + horror layers, highlight).
    void ResetAllAnimations();

protected:
    std::string  m_name = "Unnamed scene";
    Bounds       m_bounds;
    glm::vec3    m_spawnPosition{0.0f};
    float        m_spawnYawDeg = -90.0f;  // -90 = facing -Z
    glm::vec3    m_fogColor{0.02f, 0.02f, 0.03f};
    float        m_fogDensity = 0.0f;     // 0 = no fog. Try 0.03 - 0.08 for a creepy haze.
    std::string  m_musicPath;             // e.g. "assets/sounds/bigtop_music_box.mp3"
    LightManager m_lights;
    std::vector<std::unique_ptr<SceneObject>> m_objects;
};
