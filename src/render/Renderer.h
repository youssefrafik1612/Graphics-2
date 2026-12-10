#pragma once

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
    bool Init();
    void Release();

    void BeginFrame(int fbWidth, int fbHeight, const glm::vec3& clearColor);

    void DrawWorld(const Scene& scene, const Player& player,
                   const CameraController& camera, const HorrorEffect& horror);

    void DrawLightGizmos(const Scene& scene, const CameraController& camera);

    const Shader& WorldShader() const { return m_world; }

    bool showLightGizmos = true;

private:
    Shader m_world;
    Shader m_gizmo;
    Mesh   m_gizmoCube;
};
