#pragma once

#include "lighting/Lights.h"

#include <vector>

class Shader;
class Input;
class Player;
class Mesh;

class LightManager
{
public:
    static constexpr int kMaxPointLights = 4;
    static constexpr int kMaxSpotLights  = 2;

    DirectionalLight& Directional() { return m_dir; }
    PointLight*       AddPointLight(const PointLight& light);
    SpotLight*        AddSpotLight(const SpotLight& light);

    void CaptureBaseState();

    void HandleInput(const Input& input);

    void Update(float dt, float timeSeconds, const Player& player);

    void SetEffectParams(const LightEffectParams& params) { m_effects = params; }

    void Upload(const Shader& shader) const;

    void DrawGizmos(const Shader& gizmoShader, const Mesh& cube) const;

    const DirectionalLight&        GetDirectional() const { return m_dir; }
    const std::vector<PointLight>& GetPointLights() const { return m_points; }
    const std::vector<SpotLight>&  GetSpotLights()  const { return m_spots; }
    bool HasAllThreeTypes() const;

    float userBrightness = 1.0f;
    int   colorPreset = 0;
    bool  autoAnimate = true;
    bool  flashlightOn = true;
    bool  sunOn = true;

private:

    DirectionalLight        m_dir;
    std::vector<PointLight> m_points;
    std::vector<SpotLight>  m_spots;

    DirectionalLight        m_baseDir;
    std::vector<PointLight> m_basePoints;
    std::vector<SpotLight>  m_baseSpots;
    bool                    m_hasBase = false;

    LightEffectParams       m_effects;
};
