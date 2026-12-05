#include "interaction/Animation.h"

#include "core/MathUtils.h"

#include <cmath>
#include <utility>

namespace
{
    constexpr float kTwoPi = 6.28318530718f;

    // Smallest duration / rate we accept, so a 0 in the scene code never divides by zero.
    constexpr float kMinTime = 0.0001f;

    // Unit axis; falls back to +Y if the scene passed a zero vector.
    glm::vec3 SafeAxis(const glm::vec3& axis)
    {
        const float len = glm::length(axis);
        return len > 1e-6f ? axis / len : glm::vec3(0.0f, 1.0f, 0.0f);
    }

    // Smooth 0 -> 1 -> 0 wave. Starts at 0, so every animation begins at its initial state.
    float Wave01(float cycles)
    {
        return 0.5f - 0.5f * std::cos(kTwoPi * cycles);
    }
}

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
    // Continuous spin. Wrapped to [0, 360) so the angle never grows huge.
    m_elapsed += dt;
    const float angle = std::fmod(m_speed * m_elapsed, 360.0f);
    state.rotationDeg = SafeAxis(m_axis) * angle;
}

// ---------------------------------------------------------------- Translate

TranslateAnimation::TranslateAnimation(const glm::vec3& offset, float secondsPerCycle, bool pingPong)
    : m_offset(offset), m_cycle(secondsPerCycle), m_pingPong(pingPong)
{
}

void TranslateAnimation::Update(float dt, AnimState& state)
{
    m_elapsed += dt;
    const float cycle = m_cycle > kMinTime ? m_cycle : kMinTime;

    if (m_pingPong)
    {
        // There and back forever: 0 -> offset -> 0 once per cycle.
        state.offset = m_offset * Wave01(m_elapsed / cycle);
    }
    else
    {
        // Slide once with ease-in-out, then stay.
        state.offset = m_offset * MathUtils::SmoothStep(m_elapsed / cycle);
    }
}

// ---------------------------------------------------------------- Scale

ScaleAnimation::ScaleAnimation(float minScale, float maxScale, float pulsesPerSecond)
    : m_min(minScale), m_max(maxScale), m_rate(pulsesPerSecond)
{
}

void ScaleAnimation::Update(float dt, AnimState& state)
{
    // Uniform pulse min -> max -> min, m_rate times per second.
    m_elapsed += dt;
    const float t = Wave01(m_elapsed * m_rate);
    state.scale = glm::vec3(MathUtils::Lerp(m_min, m_max, t));
}

// ---------------------------------------------------------------- Color

ColorAnimation::ColorAnimation(const glm::vec4& fromColor, const glm::vec4& toColor, float cyclesPerSecond, bool pingPong)
    : m_from(fromColor), m_to(toColor), m_rate(cyclesPerSecond), m_pingPong(pingPong)
{
}

void ColorAnimation::Update(float dt, AnimState& state)
{
    m_elapsed += dt;

    float t;
    if (m_pingPong)
    {
        // from -> to -> from, m_rate times per second.
        t = Wave01(m_elapsed * m_rate);
    }
    else
    {
        // Fade once (takes 1 / m_rate seconds), then hold the target colour.
        const float rate = m_rate > kMinTime ? m_rate : kMinTime;
        t = MathUtils::SmoothStep(m_elapsed * rate);
    }

    state.tint = glm::mix(m_from, m_to, t);
}

// ---------------------------------------------------------------- Hinge

HingeAnimation::HingeAnimation(float openAngleDeg, float openSeconds, const glm::vec3& axis)
    : m_angle(openAngleDeg), m_seconds(openSeconds), m_axis(axis)
{
}

void HingeAnimation::Update(float dt, AnimState& state)
{
    // Open smoothly around SceneObject::pivot, then hold the open angle.
    m_elapsed += dt;
    const float seconds = m_seconds > kMinTime ? m_seconds : kMinTime;
    const float t = MathUtils::SmoothStep(m_elapsed / seconds);
    state.rotationDeg = SafeAxis(m_axis) * (m_angle * t);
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

// ---------------------------------------------------------------- Delayed

DelayedAnimation::DelayedAnimation(float delaySeconds, std::unique_ptr<Animation> child)
    : m_delay(delaySeconds), m_child(std::move(child))
{
}

AnimationType DelayedAnimation::Type() const
{
    return m_child ? m_child->Type() : AnimationType::Composite;
}

void DelayedAnimation::CollectTypes(std::vector<AnimationType>& out) const
{
    if (m_child) m_child->CollectTypes(out);
}

void DelayedAnimation::Start(AnimState& state)
{
    Animation::Start(state);
    m_childStarted = false;
}

void DelayedAnimation::Update(float dt, AnimState& state)
{
    m_elapsed += dt;
    if (!m_child || m_elapsed < m_delay) return;
    if (!m_childStarted)
    {
        m_child->Start(state);
        m_childStarted = true;
        return;
    }
    m_child->Update(dt, state);
}

void DelayedAnimation::Reset(AnimState& state)
{
    if (m_child) m_child->Reset(state);
    m_childStarted = false;
    Animation::Reset(state);
}

// ---------------------------------------------------------------- Pop

PopAnimation::PopAnimation(const glm::vec3& offset, float scale, float seconds)
    : m_offset(offset), m_scale(scale), m_seconds(seconds > 0.0f ? seconds : 0.01f)
{
}

void PopAnimation::CollectTypes(std::vector<AnimationType>& out) const
{
    out.push_back(AnimationType::Translate);
    out.push_back(AnimationType::Scale);
}

void PopAnimation::Update(float dt, AnimState& state)
{
    m_elapsed += dt;
    const float t = MathUtils::Clamp01(m_elapsed / m_seconds);
    const float k = 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t);  // ease-out cubic: lunges, then stops dead
    state.offset = m_offset * k;
    state.scale = glm::vec3(MathUtils::Lerp(1.0f, m_scale, k));
}

// ---------------------------------------------------------------- Flicker

FlickerAnimation::FlickerAnimation(const glm::vec4& onColor, const glm::vec4& finalColor,
                                   float stutterSeconds, float blackoutSeconds)
    : m_on(onColor), m_final(finalColor), m_stutter(stutterSeconds), m_blackout(blackoutSeconds)
{
}

void FlickerAnimation::Update(float dt, AnimState& state)
{
    m_elapsed += dt;
    const float t = m_elapsed;
    if (t < m_stutter)
    {
        // Dying bulbs: a new random on/off decision 14 times a second, catching more
        // often as they "warm up". Same time = same result, so linked objects stay in sync.
        const float slot = std::floor(t * 14.0f);
        const float chance = 0.3f + 0.45f * (t / m_stutter);
        if (MathUtils::Hash(slot * 7.31f + 1.7f) < chance)
            state.tint = m_on * (0.7f + 0.6f * MathUtils::Hash(slot * 3.17f + 9.2f));
        else
            state.tint = glm::vec4(0.12f, 0.12f, 0.12f, 1.0f);
    }
    else if (t < m_stutter + m_blackout)
    {
        state.tint = glm::vec4(0.03f, 0.03f, 0.03f, 1.0f);  // everything dies
    }
    else
    {
        // Slams on, then a heartbeat pulse: a strong beat and a weaker one, ~70 bpm.
        const float k = t - m_stutter - m_blackout;
        const float phase = k * 1.15f - std::floor(k * 1.15f);
        const float beat = std::exp(-phase * 30.0f) + 0.6f * std::exp(-std::fabs(phase - 0.25f) * 30.0f);
        state.tint = m_final * (0.85f + 0.45f * beat);
    }
    state.tint.a = 1.0f;
}
