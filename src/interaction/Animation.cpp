#include "interaction/Animation.h"

#include "core/MathUtils.h"

#include <cmath>
#include <utility>

const char* AnimationTypeName(AnimationType type)
{
    switch (type)
    {
    case AnimationType::Rotate:    return "Rotate";
    case AnimationType::Translate: return "Translate";
    case AnimationType::Scale:     return "Scale";
    case AnimationType::Color:     return "Color";
    case AnimationType::Hinge:     return "Hinge";
    case AnimationType::Composite: return "Composite";
    }
    return "?";
}

// ---------------------------------------------------------------- base

void Animation::CollectTypes(std::vector<AnimationType>& out) const
{
    out.push_back(Type());
}

void Animation::Start(AnimState& state)
{
    (void)state;
    m_elapsed = 0.0f;
}

void Animation::Reset(AnimState& state)
{
    state.Reset();
    m_elapsed = 0.0f;
}

// ---------------------------------------------------------------- Rotate

RotateAnimation::RotateAnimation(const glm::vec3& axis, float degreesPerSecond)
    : m_axis(axis), m_speed(degreesPerSecond)
{
}

void RotateAnimation::Update(float dt, AnimState& state)
{
    // TODO(WP2): advance m_elapsed by dt and turn the object continuously:
    //   state.rotationDeg = normalized m_axis * (m_speed * m_elapsed)
    (void)dt;
    (void)state;
}

// ---------------------------------------------------------------- Translate

TranslateAnimation::TranslateAnimation(const glm::vec3& offset, float secondsPerCycle, bool pingPong)
    : m_offset(offset), m_cycle(secondsPerCycle), m_pingPong(pingPong)
{
}

void TranslateAnimation::Update(float dt, AnimState& state)
{
    // TODO(WP2): advance m_elapsed and set state.offset:
    //   pingPong: smooth there-and-back, e.g. m_offset * (0.5 - 0.5 * cos(2*pi * m_elapsed / m_cycle))
    //   else:     slide once and stay, e.g. m_offset * MathUtils::SmoothStep(m_elapsed / m_cycle)
    (void)dt;
    (void)state;
}

// ---------------------------------------------------------------- Scale

ScaleAnimation::ScaleAnimation(float minScale, float maxScale, float pulsesPerSecond)
    : m_min(minScale), m_max(maxScale), m_rate(pulsesPerSecond)
{
}

void ScaleAnimation::Update(float dt, AnimState& state)
{
    // TODO(WP2): advance m_elapsed and pulse state.scale (uniform) between m_min and m_max,
    //   m_rate pulses per second (a sine wave mapped to 0..1 works well).
    (void)dt;
    (void)state;
}

// ---------------------------------------------------------------- Color

ColorAnimation::ColorAnimation(const glm::vec4& fromColor, const glm::vec4& toColor, float cyclesPerSecond, bool pingPong)
    : m_from(fromColor), m_to(toColor), m_rate(cyclesPerSecond), m_pingPong(pingPong)
{
}

void ColorAnimation::Update(float dt, AnimState& state)
{
    // TODO(WP2): advance m_elapsed and blend state.tint from m_from to m_to
    //   (glm::mix). pingPong: back and forth m_rate times per second; else fade once and hold.
    (void)dt;
    (void)state;
}

// ---------------------------------------------------------------- Hinge

HingeAnimation::HingeAnimation(float openAngleDeg, float openSeconds, const glm::vec3& axis)
    : m_angle(openAngleDeg), m_seconds(openSeconds), m_axis(axis)
{
}

void HingeAnimation::Update(float dt, AnimState& state)
{
    // TODO(WP2): advance m_elapsed and open smoothly, then hold:
    //   t = SmoothStep(m_elapsed / m_seconds); state.rotationDeg = normalized m_axis * (m_angle * t)
    //   (SceneObject::pivot decides where the hinge is.)
    (void)dt;
    (void)state;
}

// ---------------------------------------------------------------- Composite

CompositeAnimation& CompositeAnimation::Add(std::unique_ptr<Animation> child)
{
    if (child) m_children.push_back(std::move(child));
    return *this;
}

void CompositeAnimation::CollectTypes(std::vector<AnimationType>& out) const
{
    for (const auto& c : m_children) c->CollectTypes(out);
}

void CompositeAnimation::Start(AnimState& state)
{
    Animation::Start(state);
    for (auto& c : m_children) c->Start(state);
}

void CompositeAnimation::Update(float dt, AnimState& state)
{
    m_elapsed += dt;
    for (auto& c : m_children) c->Update(dt, state);
}

void CompositeAnimation::Reset(AnimState& state)
{
    for (auto& c : m_children) c->Reset(state);
    Animation::Reset(state);
}
