#pragma once

#include "camera/CameraTypes.h"
#include "core/Config.h"

#include <glm/glm.hpp>
#include <memory>
#include <string>
#include <vector>

class Animation;
class SceneObject;

struct InteractionCamera
{
    float     distance = 2.5f;
    float     yawDeg = 0.0f;
    float     pitchDeg = 15.0f;
    glm::vec3 targetOffset{0.0f};
    float     fovDeg = 45.0f;
};

struct InteractableSettings
{
    std::string       prompt = "Press E to interact";
    float             triggerDistance = Config::kDefaultTriggerDistance;
    float             triggerAngleDeg = Config::kDefaultTriggerAngleDeg;
    InteractionCamera camera;
    float             duration = Config::kDefaultInteractionTime;
    float             cameraMoveTime = Config::kFocusMoveTime;
    std::string       sound;
};

class Interactable
{
public:
    Interactable(const InteractableSettings& settings, std::unique_ptr<Animation> animation);
    ~Interactable();

    bool CanTrigger(const glm::vec3& playerPosition, const glm::vec3& playerLookDir,
                    const glm::vec3& objectCenter) const;

    float DistanceTo(const glm::vec3& playerPosition, const glm::vec3& objectCenter) const;

    CameraPose ComputeCameraPose(const glm::vec3& objectCenter) const;

    void Start(SceneObject& owner);
    void Update(float dt, SceneObject& owner);
    void Reset(SceneObject& owner);

    void AddLinked(SceneObject& object, std::unique_ptr<Animation> animation);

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
