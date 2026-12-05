#pragma once
// =====================================================================
//  Interactable.h  -  makes a SceneObject respond to the E key.
//
//  Spec rules this class owns:
//   * each object has ITS OWN interaction range: a distance AND a
//     viewing angle. Outside either one, E must do nothing.
//   * each object has ITS OWN camera position (distance + angle) that
//     the camera flies to, so the object fills most of the view.
//   * afterwards the object returns to its initial state.
//
//  Attach one with SceneObject::MakeInteractable(settings, animation).
//  Owner: WP2 (Interactions & HUD)
// =====================================================================
#include "camera/CameraTypes.h"
#include "core/Config.h"

#include <glm/glm.hpp>
#include <memory>
#include <string>
#include <vector>

class Animation;
class SceneObject;

// Camera placement during the interaction, relative to the object's centre.
struct InteractionCamera
{
    float     distance = 2.5f;       // metres from the object's bounding-box centre
    float     yawDeg = 0.0f;         // 0 = camera on the object's +Z side looking toward -Z, 90 = +X side
    float     pitchDeg = 15.0f;      // > 0 = camera above the object looking down
    glm::vec3 targetOffset{0.0f};    // shifts the look-at point from the centre (metres)
    float     fovDeg = 45.0f;        // narrower = object fills more of the screen
};

struct InteractableSettings
{
    std::string       prompt = "Press E to interact";
    float             triggerDistance = Config::kDefaultTriggerDistance;  // metres (floor distance to the centre)
    float             triggerAngleDeg = Config::kDefaultTriggerAngleDeg;  // max angle between view and object
    InteractionCamera camera;
    float             duration = Config::kDefaultInteractionTime;         // seconds the animation plays
    float             cameraMoveTime = Config::kFocusMoveTime;            // seconds to fly in and out
    std::string       sound;                                              // optional, e.g. "assets/sounds/door.wav"
};

class Interactable
{
public:
    Interactable(const InteractableSettings& settings, std::unique_ptr<Animation> animation);
    ~Interactable();

    // Spec: true only when the player is within triggerDistance AND looking within triggerAngleDeg.
    bool CanTrigger(const glm::vec3& playerPosition, const glm::vec3& playerLookDir,
                    const glm::vec3& objectCenter) const;

    // Floor distance from the player to the object's centre (used to pick the nearest).
    float DistanceTo(const glm::vec3& playerPosition, const glm::vec3& objectCenter) const;

    // The camera pose for this object, built from settings.camera.
    CameraPose ComputeCameraPose(const glm::vec3& objectCenter) const;

    // Animation control (InteractionSystem calls these).
    void Start(SceneObject& owner);              // starts the animation
    void Update(float dt, SceneObject& owner);   // advances it, writes owner.interactionAnim
    void Reset(SceneObject& owner);              // back to the initial state

    // Another object that animates together with this one when E is pressed
    // (e.g. a wardrobe's two doors + what jumps out). Started, updated and reset with it.
    void AddLinked(SceneObject& object, std::unique_ptr<Animation> animation);

    // Every animation type this interaction uses (own + linked objects), for the requirement check.
    void CollectTypes(std::vector<int>& out) const;

    bool  IsRunning() const  { return m_running; }
    float Elapsed() const    { return m_elapsed; }
    bool  IsFinished() const { return m_elapsed >= m_settings.duration; }

    const InteractableSettings& Settings() const { return m_settings; }
    InteractableSettings&       Settings()       { return m_settings; }
    Animation*                  GetAnimation() const { return m_animation.get(); }

private:
    InteractableSettings       m_settings;
    std::unique_ptr<Animation> m_animation;
    struct Linked
    {
        SceneObject*               object = nullptr;
        std::unique_ptr<Animation> animation;
    };
    std::vector<Linked>        m_linked;
    bool                       m_running = false;
    float                      m_elapsed = 0.0f;
};
