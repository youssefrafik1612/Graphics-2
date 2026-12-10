#pragma once

#include <functional>
#include <string>

class CameraController;
class Player;
class Scene;
class SceneObject;

class InteractionSystem
{
public:

    void UpdateHover(const Player& player, Scene& scene);

    bool TryInteract(const Player& player, Scene& scene, CameraController& camera);

    void Update(float dt, CameraController& camera);

    void Cancel(CameraController& camera);

    bool         IsBusy() const { return m_state != State::Idle; }
    SceneObject* GetHovered() const { return m_hovered; }
    SceneObject* GetActive() const  { return m_active; }
    std::string  GetPrompt() const;

    std::function<void(SceneObject&)> onStarted;
    std::function<void(SceneObject&)> onFinished;

private:

    SceneObject* FindBestTarget(const Player& player, Scene& scene) const;

    enum class State { Idle, FlyingIn, Playing, FlyingOut };
    State        m_state = State::Idle;
    SceneObject* m_active = nullptr;
    SceneObject* m_hovered = nullptr;
};
