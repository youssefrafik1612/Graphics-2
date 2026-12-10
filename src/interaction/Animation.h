#pragma once

#include "scene/AnimState.h"

#include <glm/glm.hpp>
#include <memory>
#include <vector>

enum class AnimationType
{
    Rotate,
    Translate,
    Scale,
    Color,
    Hinge,
    Composite
};

const char* AnimationTypeName(AnimationType type);

class Animation
{
public:
    virtual ~Animation() = default;

    virtual AnimationType Type() const = 0;

    virtual void CollectTypes(std::vector<AnimationType>& out) const;

    virtual void Start(AnimState& state);

    virtual void Update(float dt, AnimState& state) = 0;

    virtual void Reset(AnimState& state);

    float Elapsed() const { return m_elapsed; }

protected:
    float m_elapsed = 0.0f;
};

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

class FlickerAnimation : public Animation
{
public:
    FlickerAnimation(const glm::vec4& onColor, const glm::vec4& finalColor,
                     float stutterSeconds, float blackoutSeconds);
    AnimationType Type() const override { return AnimationType::Color; }
    void Update(float dt, AnimState& state) override;

private:
    glm::vec4 m_on;
    glm::vec4 m_final;
    float     m_stutter;
    float     m_blackout;
};

class DelayedAnimation : public Animation
{
public:
    DelayedAnimation(float delaySeconds, std::unique_ptr<Animation> child);
    AnimationType Type() const override;
    void CollectTypes(std::vector<AnimationType>& out) const override;
    void Start(AnimState& state) override;
    void Update(float dt, AnimState& state) override;
    void Reset(AnimState& state) override;

private:
    float                      m_delay;
    std::unique_ptr<Animation> m_child;
    bool                       m_childStarted = false;
};

class PopAnimation : public Animation
{
public:
    PopAnimation(const glm::vec3& offset, float scale, float seconds);
    AnimationType Type() const override { return AnimationType::Translate; }
    void CollectTypes(std::vector<AnimationType>& out) const override;
    void Update(float dt, AnimState& state) override;

private:
    glm::vec3 m_offset;
    float     m_scale;
    float     m_seconds;
};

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
