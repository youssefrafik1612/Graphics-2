#include "render/Renderer.h"

#include "camera/CameraController.h"
#include "core/GL.h"
#include "effects/HorrorEffect.h"
#include "player/Player.h"
#include "render/Primitives.h"
#include "scene/Scene.h"

#include <iostream>

bool Renderer::Init()
{
    if (!m_world.Load("shaders/scene.vert", "shaders/scene.frag"))
    {
        std::cerr << "[Renderer] scene shader failed\n";
        return false;
    }
    if (!m_gizmo.Load("shaders/light_cube.vert", "shaders/light_cube.frag"))
    {
        std::cerr << "[Renderer] light_cube shader failed\n";
        return false;
    }
    m_gizmoCube = Primitives::CreateBox(glm::vec3(1.0f), 0, 0.0f);
    return true;
}

void Renderer::Release()
{
    m_gizmoCube.Release();
    m_gizmo.Release();
    m_world.Release();
}

void Renderer::BeginFrame(int fbWidth, int fbHeight, const glm::vec3& clearColor)
{
    glViewport(0, 0, fbWidth, fbHeight);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    glClearColor(clearColor.r, clearColor.g, clearColor.b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::DrawWorld(const Scene& scene, const Player& player,
                         const CameraController& camera, const HorrorEffect& horror)
{
    m_world.use();
    m_world.setMat4("view", camera.GetView());
    m_world.setMat4("projection", camera.GetProjection());
    m_world.setVec3("viewPos", camera.GetPosition());

    scene.Lights().Upload(m_world);

    m_world.setVec3("fogColor", scene.GetFogColor());
    m_world.setFloat("fogDensity", scene.GetFogDensity());
    horror.ApplyToShader(m_world);
    if (camera.IsOrthographic())
        m_world.setFloat("fogDensity", 0.0f);  // planar views stand far away: fog would hide the room

    // While the camera focuses on an object, nothing is hidden by the planar-view rules.
    const ViewMode drawMode = camera.IsFocusActive() ? ViewMode::FirstPerson : camera.GetViewMode();
    scene.Draw(m_world, drawMode);

    // In first person the camera is inside the head: don't draw the body. Also hide it
    // while the camera shows an interaction close-up, or the player would block the view.
    if (camera.GetViewMode() != ViewMode::FirstPerson && !camera.IsFocusActive())
        player.Draw(m_world);
}

void Renderer::DrawLightGizmos(const Scene& scene, const CameraController& camera)
{
    m_gizmo.use();
    m_gizmo.setMat4("view", camera.GetView());
    m_gizmo.setMat4("projection", camera.GetProjection());
    scene.Lights().DrawGizmos(m_gizmo, m_gizmoCube);
}
