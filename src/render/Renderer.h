#pragma once
// =====================================================================
//  Renderer.h  -  draws the 3D world for one frame.
//  Owns shaders/scene.* (lit, textured models) and shaders/light_cube.*
//  (light gizmos). Every shader uniform the world uses is set here or in
//  the module that owns it (LightManager::Upload, HorrorEffect::ApplyToShader,
//  SceneObject::Draw, Mesh::Draw).
//  Owner: WP1 (Player, Camera & Core)
// =====================================================================
#include "render/Mesh.h"
#include "render/Shader.h"

#include <glm/glm.hpp>

class CameraController;
class HorrorEffect;
class Player;
class Scene;

class Renderer
{
public:
    bool Init();     // compiles the world + gizmo shaders
    void Release();

    void BeginFrame(int fbWidth, int fbHeight, const glm::vec3& clearColor);

    // Camera, lights, fog and horror uniforms, then every object + the player.
    void DrawWorld(const Scene& scene, const Player& player,
                   const CameraController& camera, const HorrorEffect& horror);

    // Small unlit cubes where the point / spot lights are (toggle: Keys::ToggleGizmos).
    void DrawLightGizmos(const Scene& scene, const CameraController& camera);

    const Shader& WorldShader() const { return m_world; }

    bool showLightGizmos = true;

private:
    Shader m_world;
    Shader m_gizmo;
    Mesh   m_gizmoCube;
};
