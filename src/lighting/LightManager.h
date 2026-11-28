#pragma once
// =====================================================================
//  LightManager.h  -  the lights of ONE scene (each Scene owns one).
//
//  Flow every frame:
//    base lights (set in Scene::Load)
//      -> user changes (keys: brightness, colour, flashlight, sun)
//      -> automatic animation (flicker / pulse / colour cycle)
//      -> horror effects (LightEffectParams from HorrorEffect)
//      -> flashlight follows the player
//      = current lights  -> Upload() to shaders/scene.frag
//  Because everything is recomputed from the base, effects never drift.
//  Owner: WP3 (Lighting & Horror)
// =====================================================================
#include "lighting/Lights.h"

#include <vector>

class Shader;
class Input;
class Player;
class Mesh;

class LightManager
{
public:
    static constexpr int kMaxPointLights = 4;  // must equal MAX_POINT_LIGHTS in shaders/scene.frag
    static constexpr int kMaxSpotLights  = 2;  // must equal MAX_SPOT_LIGHTS  in shaders/scene.frag

    // ---------- setup (inside Scene::Load) ----------
    DirectionalLight& Directional() { return m_dir; }
    PointLight*       AddPointLight(const PointLight& light);  // nullptr when full
    SpotLight*        AddSpotLight(const SpotLight& light);    // nullptr when full
    // Call at the END of Scene::Load: remembers the "normal" lights.
    void CaptureBaseState();

    // ---------- per frame ----------
    // WP3: Keys::LightBrighter / LightDimmer / LightColor / LightAuto / Flashlight / SunToggle.
    void HandleInput(const Input& input);
    // WP3: rebuilds the current lights from the base (see the flow at the top).
    void Update(float dt, float timeSeconds, const Player& player);
    // HorrorEffect writes this every frame (dim / flicker / sway / tint).
    void SetEffectParams(const LightEffectParams& params) { m_effects = params; }
    // Sends every light to the scene shader (uniform names = scene.frag).
    void Upload(const Shader& shader) const;
    // Small unlit cubes at the point / spot lights (not the flashlight).
    void DrawGizmos(const Shader& gizmoShader, const Mesh& cube) const;

    // ---------- queries ----------
    const DirectionalLight&        GetDirectional() const { return m_dir; }
    const std::vector<PointLight>& GetPointLights() const { return m_points; }
    const std::vector<SpotLight>&  GetSpotLights()  const { return m_spots; }
    bool HasAllThreeTypes() const;  // spec check: directional + point + spot present

    // ---------- user controls (changed by HandleInput, used by Update) ----------
    float userBrightness = 1.0f;  // '+' / '-'
    int   colorPreset = 0;        // 'B' cycles point-light colours
    bool  autoAnimate = true;     // 'L' automatic light animation
    bool  flashlightOn = true;    // 'F'
    bool  sunOn = true;           // 'K'

private:
    // current lights (what gets uploaded)
    DirectionalLight        m_dir;
    std::vector<PointLight> m_points;
    std::vector<SpotLight>  m_spots;
    // "normal" lights captured at the end of Scene::Load
    DirectionalLight        m_baseDir;
    std::vector<PointLight> m_basePoints;
    std::vector<SpotLight>  m_baseSpots;
    bool                    m_hasBase = false;

    LightEffectParams       m_effects;
};
