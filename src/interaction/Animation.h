#pragma once
// =====================================================================
//  Animation.h  -  ways an object can visibly respond.
//  Spec: "Using multiple types of animation is mandatory" and
//  "the object must return to its initial state" (Reset).
//
//  An Animation only writes into an AnimState (offset / rotation /
//  scale / tint). It never touches the object's base Transform, so
//  Reset() is always exact.
//  Owner: WP2 (Interactions & HUD)
// =====================================================================
#include "scene/AnimState.h"

#include <glm/glm.hpp>
#include <memory>
#include <vector>

enum class AnimationType
{
    Rotate,     // continuous spin            (fan, globe, machine wheel)
    Translate,  // slide / float              (drawer, floating book, elevator)
    Scale,      // pulse / grow               (beating heart, glowing orb)
    Color,      // colour change              (lamp turns on, screen flickers, blood)
    Hinge,      // open to an angle and hold  (door, chest lid, cabinet)
    Composite   // several at once
};

const char* AnimationTypeName(AnimationType type);

class Animation
{
public:
    virtual ~Animation() = default;

    virtual AnimationType Type() const = 0;
    // Adds this animation's type(s) to `out` (Composite adds its children's).
    virtual void CollectTypes(std::vector<AnimationType>& out) const;

    // Called when the interaction starts: restart the clock.
    virtual void Start(AnimState& state);
    // Advance by dt seconds and write the result into `state`.
    virtual void Update(float dt, AnimState& state) = 0;
    // Back to the initial state (state.Reset(), clock to 0).
    virtual void Reset(AnimState& state);

    float Elapsed() const { return m_elapsed; }

protected:
    float m_elapsed = 0.0f;
};

// Spins continuously around `axis` (use X, Y or Z).
class RotateAnimation : public Animation
{
public:
    explicit RotateAnimation(const glm::vec3& axis = glm::vec3(0, 1, 0), float degreesPerSecond = 90.0f);
    AnimationType Type() const override { return AnimationType::Rotate; }
    void Update(float dt, AnimState& state) override;

private:
    glm::vec3 m_axis;
    float     m_speed;
};

// Moves by `offset` metres. pingPong: there and back forever; otherwise slide once and stay.
class TranslateAnimation : public Animation
{
public:
    explicit TranslateAnimation(const glm::vec3& offset, float secondsPerCycle = 2.0f, bool pingPong = true);
    AnimationType Type() const override { return AnimationType::Translate; }
    void Update(float dt, AnimState& state) override;

private:
    glm::vec3 m_offset;
    float     m_cycle;
    bool      m_pingPong;
};

// Pulses uniform size between minScale and maxScale.
class ScaleAnimation : public Animation
{
public:
    explicit ScaleAnimation(float minScale = 1.0f, float maxScale = 1.3f, float pulsesPerSecond = 1.0f);
    AnimationType Type() const override { return AnimationType::Scale; }
    void Update(float dt, AnimState& state) override;

private:
    float m_min;
    float m_max;
    float m_rate;
};

// Blends the tint between two colours. pingPong: back and forth; otherwise fade once and stay.
class ColorAnimation : public Animation
{
public:
    ColorAnimation(const glm::vec4& fromColor, const glm::vec4& toColor,
                   float cyclesPerSecond = 0.5f, bool pingPong = true);
    AnimationType Type() const override { return AnimationType::Color; }
    void Update(float dt, AnimState& state) override;

private:
    glm::vec4 m_from;
    glm::vec4 m_to;
    float     m_rate;
    bool      m_pingPong;
};

// Opens to `openAngleDeg` around SceneObject::pivot in `openSeconds`, then holds.
// Set the object's pivot to the hinge edge (e.g. pivot = {-0.45f, 0, 0} for a 0.9 m door).
class HingeAnimation : public Animation
{
public:
    explicit HingeAnimation(float openAngleDeg = 90.0f, float openSeconds = 1.0f,
                            const glm::vec3& axis = glm::vec3(0, 1, 0));
    AnimationType Type() const override { return AnimationType::Hinge; }
    void Update(float dt, AnimState& state) override;

private:
    float     m_angle;
    float     m_seconds;
    glm::vec3 m_axis;
};

// Runs several animations at the same time (e.g. spin AND change colour).
// Children should write different fields (rotation vs tint...), otherwise the last one wins.
class CompositeAnimation : public Animation
{
public:
    CompositeAnimation& Add(std::unique_ptr<Animation> child);
    AnimationType Type() const override { return AnimationType::Composite; }
    void CollectTypes(std::vector<AnimationType>& out) const override;
    void Start(AnimState& state) override;
    void Update(float dt, AnimState& state) override;
    void Reset(AnimState& state) override;

private:
    std::vector<std::unique_ptr<Animation>> m_children;
};
