#pragma once
// =====================================================================
//  InteractionSystem.h  -  the E-key flow, one interaction at a time:
//
//    Idle --E (in range + angle)--> FlyingIn --camera arrived--> Playing
//         <--object reset-- FlyingOut <--duration over (or E again)--
//
//  While busy, the Application freezes player movement.
//  Owner: WP2 (Interactions & HUD)
// =====================================================================
#include <functional>
#include <string>

class CameraController;
class Player;
class Scene;
class SceneObject;

class InteractionSystem
{
public:
    // Every frame while Idle: find the best target in range and highlight it (HUD prompt).
    void UpdateHover(const Player& player, Scene& scene);

    // The player pressed E. Starts an interaction if a target is in range + angle.
    // Returns true if one started. Does nothing (returns false) when out of range.
    bool TryInteract(const Player& player, Scene& scene, CameraController& camera);

    // Drives the state machine (camera fly-in, animation, fly-out, reset).
    void Update(float dt, CameraController& camera);

    // Abort now (scene switch): object reset, camera back to normal navigation.
    void Cancel(CameraController& camera);

    bool         IsBusy() const { return m_state != State::Idle; }
    SceneObject* GetHovered() const { return m_hovered; }
    SceneObject* GetActive() const  { return m_active; }
    std::string  GetPrompt() const;  // HUD text, "" when nothing is in range

    // Optional hooks (the Application plays sounds here).
    std::function<void(SceneObject&)> onStarted;
    std::function<void(SceneObject&)> onFinished;

private:
    // Nearest interactable whose CanTrigger() is true, or nullptr.
    SceneObject* FindBestTarget(const Player& player, Scene& scene) const;

    enum class State { Idle, FlyingIn, Playing, FlyingOut };
    State        m_state = State::Idle;
    SceneObject* m_active = nullptr;
    SceneObject* m_hovered = nullptr;
};
