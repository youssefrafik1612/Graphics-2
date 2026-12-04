#include "lighting/LightManager.h"

#include "core/Config.h"
#include "core/Input.h"
#include "core/MathUtils.h"
#include "player/Player.h"
#include "render/Mesh.h"
#include "render/Shader.h"

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>

PointLight* LightManager::AddPointLight(const PointLight& light)
{
    if (static_cast<int>(m_points.size()) >= kMaxPointLights)
    {
        std::cerr << "[Lights] too many point lights (max " << kMaxPointLights << ")\n";
        return nullptr;
    }
    m_points.push_back(light);
    return &m_points.back();
}

SpotLight* LightManager::AddSpotLight(const SpotLight& light)
{
    if (static_cast<int>(m_spots.size()) >= kMaxSpotLights)
    {
        std::cerr << "[Lights] too many spot lights (max " << kMaxSpotLights << ")\n";
        return nullptr;
    }
    m_spots.push_back(light);
    return &m_spots.back();
}

void LightManager::CaptureBaseState()
{
    m_baseDir = m_dir;
    m_basePoints = m_points;
    m_baseSpots = m_spots;
    m_hasBase = true;
}

void LightManager::HandleInput(const Input& input)
{
    // TODO(WP3): react to the light keys (see Keys:: in core/Config.h):
    //   Keys::LightBrighter / LightDimmer -> change userBrightness (clamp e.g. 0.1 .. 3)
    //   Keys::LightColor                  -> colorPreset = (colorPreset + 1) % N
    //                                        (carnival palette: warm bulb, red, green, purple)
    //   Keys::LightAuto                   -> autoAnimate = !autoAnimate
    //   Keys::Flashlight                  -> flashlightOn = !flashlightOn
    //   Keys::SunToggle                   -> sunOn = !sunOn
    // Use input.WasPressed(key) for toggles and input.IsDown(key) for holding.
    if (input.WasPressed(Keys::LightBrighter))
        userBrightness = std::min(userBrightness + 0.1f, 3.0f);
    if (input.WasPressed(Keys::LightDimmer))
        userBrightness = std::max(userBrightness - 0.1f, 0.1f);
    if (input.WasPressed(Keys::LightColor))
        colorPreset = (colorPreset + 1) % 5;
    if (input.WasPressed(Keys::SunToggle))
        sunOn = !sunOn;
    if (input.WasPressed(Keys::Flashlight))
        flashlightOn = !flashlightOn;
    if (input.WasPressed(Keys::LightAuto))
        autoAnimate = !autoAnimate;
}

void LightManager::Update(float dt, float timeSeconds, const Player& player)
{
    // Start every frame from the "normal" lights so effects never accumulate.
    if (m_hasBase)
    {
        m_dir = m_baseDir;
        m_points = m_basePoints;
        m_spots = m_baseSpots;
    }

    m_dir.enabled = m_dir.enabled && sunOn;
    m_dir.intensity *= userBrightness;
    for (PointLight& light : m_points)
        light.intensity *= userBrightness;
    for (SpotLight& light : m_spots)
    {
        light.intensity *= userBrightness;
        if (light.attachToPlayer)
            light.enabled = light.enabled && flashlightOn;
    }

    if (colorPreset != 0)
    {
        const glm::vec3 palette[] = {
            {1.0f, 0.75f, 0.45f},  // warm bulb
            {1.0f, 0.20f, 0.15f},  // red
            {0.30f, 1.0f, 0.40f},  // green
            {0.65f, 0.30f, 1.0f}   // purple
        };
        for (PointLight& light : m_points)
            light.color = palette[colorPreset - 1];
    }

    if (autoAnimate)
    {
        int i = 0;
        for (PointLight& light : m_points)
        {
            if (light.flicker)
            {
                float noise = MathUtils::Noise1D(timeSeconds * 12.0f);
                light.intensity *= 0.55f + 0.45f * noise;
            }
            else
            {
                light.intensity *= 0.75f + 0.25f * std::sin(timeSeconds * 2.0f + i);
            }
            i++;
        }
    }

    //Dimming
    m_dir.intensity *= m_effects.dim;
    for (PointLight& light : m_points)
        light.intensity *= m_effects.dim;

    for (SpotLight& light : m_spots)
        light.intensity *= m_effects.dim;

    //Horror tint
    m_dir.color *= m_effects.tint;
    for (PointLight& light : m_points)
        light.color *= m_effects.tint;

    for (SpotLight& light : m_spots)
        light.color *= m_effects.tint;

    //Horror flickering
    float noise = MathUtils::Noise1D(timeSeconds * 15.0f);
    float flickerAmount = 1.0f - m_effects.flicker * (0.5f + 0.5f * noise);
    m_dir.intensity *= flickerAmount;
    for (PointLight& light : m_points)
        light.intensity *= flickerAmount;

    for (SpotLight& light : m_spots)
        light.intensity *= flickerAmount;

    //Swaying
    for (SpotLight& light : m_spots)
    {
        if (!light.attachToPlayer)
        {
            light.direction.x += std::sin(timeSeconds * 2.0f) * m_effects.sway;
            light.direction = glm::normalize(light.direction);
        }
    }
    // TODO(WP3): build the current lights on top of the base, in this order:
    //  2) automatic animation when autoAnimate is true ("light sources change their
    //     colour intensities automatically"). Circus ideas:
    //       Big Top:   string lights pulse slowly; marquee light "chases" (intensity wave)
    //       Backstage: the fluorescent tube (2nd point light) flickers with
    //                  MathUtils::Noise1D(timeSeconds * 12); the vanity bulbs buzz
    //     Tip: make the bulb models flicker too: scene object ->emissive follows the light.
    //     position = player.GetEyePosition() and direction = player.GetLookDirection().
    for (SpotLight& light : m_spots)
    {
        if (light.attachToPlayer)
        {
            light.position = player.GetEyePosition();
            light.direction = player.GetLookDirection();
        }
    }

    (void)dt;
}

void LightManager::Upload(const Shader& s) const
{
    const float dirOn = m_dir.enabled ? m_dir.intensity : 0.0f;
    s.setVec3("dirLight.direction", glm::normalize(m_dir.direction));
    s.setVec3("dirLight.ambient",  m_dir.color * m_dir.ambient * dirOn);
    s.setVec3("dirLight.diffuse",  m_dir.color * dirOn);
    s.setVec3("dirLight.specular", m_dir.color * m_dir.specular * dirOn);

    const int numPoints = std::min(static_cast<int>(m_points.size()), kMaxPointLights);
    s.setInt("numPointLights", numPoints);
    for (int i = 0; i < numPoints; ++i)
    {
        const PointLight& p = m_points[i];
        const std::string b = "pointLights[" + std::to_string(i) + "].";
        const float on = p.enabled ? p.intensity : 0.0f;
        s.setVec3(b + "position", p.position);
        s.setFloat(b + "constant", p.constant);
        s.setFloat(b + "linear", p.linear);
        s.setFloat(b + "quadratic", p.quadratic);
        s.setVec3(b + "ambient",  p.color * p.ambient * on);
        s.setVec3(b + "diffuse",  p.color * on);
        s.setVec3(b + "specular", p.color * p.specular * on);
    }

    const int numSpots = std::min(static_cast<int>(m_spots.size()), kMaxSpotLights);
    s.setInt("numSpotLights", numSpots);
    for (int i = 0; i < numSpots; ++i)
    {
        const SpotLight& p = m_spots[i];
        const std::string b = "spotLights[" + std::to_string(i) + "].";
        const float on = p.enabled ? p.intensity : 0.0f;
        s.setVec3(b + "position", p.position);
        s.setVec3(b + "direction", glm::normalize(p.direction));
        s.setFloat(b + "cutOff", std::cos(glm::radians(p.cutOffDeg)));
        s.setFloat(b + "outerCutOff", std::cos(glm::radians(p.outerCutOffDeg)));
        s.setFloat(b + "constant", p.constant);
        s.setFloat(b + "linear", p.linear);
        s.setFloat(b + "quadratic", p.quadratic);
        s.setVec3(b + "ambient",  p.color * p.ambient * on);
        s.setVec3(b + "diffuse",  p.color * on);
        s.setVec3(b + "specular", p.color * p.specular * on);
    }
}

void LightManager::DrawGizmos(const Shader& gizmoShader, const Mesh& cube) const
{
    for (const PointLight& p : m_points)
    {
        if (!p.showGizmo) continue;
        glm::mat4 m = glm::translate(glm::mat4(1.0f), p.position);
        m = glm::scale(m, glm::vec3(0.12f));
        gizmoShader.setMat4("model", m);
        gizmoShader.setVec3("lightColor", p.enabled ? p.color * std::min(p.intensity, 1.0f) : glm::vec3(0.1f));
        cube.Draw(gizmoShader);
    }
    for (const SpotLight& p : m_spots)
    {
        if (!p.showGizmo || p.attachToPlayer) continue;  // never draw a cube inside the player's eyes
        glm::mat4 m = glm::translate(glm::mat4(1.0f), p.position);
        m = glm::scale(m, glm::vec3(0.1f));
        gizmoShader.setMat4("model", m);
        gizmoShader.setVec3("lightColor", p.enabled ? p.color * std::min(p.intensity, 1.0f) : glm::vec3(0.1f));
        cube.Draw(gizmoShader);
    }
}

bool LightManager::HasAllThreeTypes() const
{
    return !m_points.empty() && !m_spots.empty();  // the directional light always exists
}
