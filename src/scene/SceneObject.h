#pragma once
// =====================================================================
//  SceneObject.h  -  one placed model in a scene.
//
//  Final model matrix (see GetModelMatrix):
//     T(position + anim offsets) * R(base rotation)
//   * T(pivot) * R(anim rotations) * T(-pivot)        <- door hinges
//   * scale-about-centre(anim scale) * S(base scale) * T(modelOffset)
//
//  Two animation layers sit on top of the base Transform:
//    interactionAnim  - written by the interaction animation (WP2)
//    horrorAnim       - written by the horror effect        (WP3)
//  Resetting an object = resetting its AnimState(s).
//  Owner: WP1 (Player, Camera & Core) - shared by everyone, change with care.
// =====================================================================
#include "camera/CameraTypes.h"
#include "scene/AnimState.h"
#include "scene/Transform.h"

#include <glm/glm.hpp>
#include <memory>
#include <string>

class Model;
class Shader;
class Animation;
class Interactable;
struct InteractableSettings;

class SceneObject
{
public:
    std::string  name;
    Model*       model = nullptr;          // owned by ResourceManager
    Transform    transform;                // base placement: position / rotation / scale
    glm::vec3    pivot{0.0f};              // point (metres, object space) that anim rotations turn around
    glm::vec3    modelOffset{0.0f};        // shifts the raw model before scaling (set by FitToHeight)
    AnimState    interactionAnim;          // WP2 writes this while an interaction plays
    AnimState    horrorAnim;               // WP3 writes this while horror mode is on
    glm::vec4    tint{1.0f};               // permanent colour multiplier
    glm::vec3    emissive{0.0f};           // self-glow (bulbs, marquee lights, lamps): lit without a light
    float        highlight = 0.0f;         // 0..1 glow: "you can interact with me" (WP2)
    float        shininess = 32.0f;        // specular exponent
    unsigned int overrideTexture = 0;      // replaces the model's diffuse map (texture untextured models!)
    bool         visible = true;
    bool         countsAsImportedModel = true;  // false for generated ground / walls / ceiling
    float        collisionRadius = 0.0f;   // > 0: the player cannot walk through it (XZ circle, metres)
    unsigned int hiddenInViews = 0;        // ViewBit() mask, e.g. hide the ceiling in the Top view
    std::string  onlyPart;                 // draw only the model parts whose name contains this ("" = all)
    std::string  hidePart;                 // skip the model parts whose name contains this
    const SceneObject* followHorrorOf = nullptr;  // parts of one object (head, doors): use that object's horrorAnim

    explicit SceneObject(std::string name = "", Model* model = nullptr);
    ~SceneObject();
    SceneObject(const SceneObject&) = delete;
    SceneObject& operator=(const SceneObject&) = delete;

    // ---- transforms ----
    glm::mat4 GetModelMatrix() const;
    glm::vec3 GetWorldCenter() const;   // bounding-box centre in world space (camera focus target)
    float     GetWorldHeight() const;   // metres
    float     GetWorldRadius() const;   // half of the larger floor footprint side, metres
    // A point in the raw model's units -> object space in metres (the space pivot uses).
    glm::vec3 ModelToObjectSpace(const glm::vec3& p) const { return transform.scale * (p + modelOffset); }

    // Uniform scale so the model is `height` metres tall, feet at transform.position.
    SceneObject& FitToHeight(float height);
    // Uniform scale so the model's largest side is `size` metres, feet at transform.position.
    SceneObject& FitToLargestSide(float size);
    // Uniform scale so the model fits INSIDE a box of `size` metres (x = width, y = height,
    // z = depth, before RotateY). Best for flat / wide things: rugs, stages, wagons.
    SceneObject& FitInside(const glm::vec3& size);
    // Keeps the scale, only moves the model so its feet are centred on transform.position.
    SceneObject& CenterOnFloor();

    // Chainable setters: AddObject(...).At(x,y,z).RotateY(90).FitToHeight(1.2f);
    SceneObject& At(float x, float y, float z) { transform.position = glm::vec3(x, y, z); return *this; }
    SceneObject& RotateY(float degrees)        { transform.rotationDeg.y = degrees; return *this; }
    SceneObject& UseTexture(unsigned int tex)  { overrideTexture = tex; return *this; }
    SceneObject& Solid(float radius)           { collisionRadius = radius; return *this; }
    SceneObject& Glow(float r, float g, float b) { emissive = glm::vec3(r, g, b); return *this; }

    // ---- per view visibility ----
    void HideInView(ViewMode mode)        { hiddenInViews |= ViewBit(mode); }
    bool IsHiddenIn(ViewMode mode) const  { return (hiddenInViews & ViewBit(mode)) != 0; }

    // Sets model / tint / highlight / material uniforms and draws.
    void Draw(const Shader& shader) const;

    // ---- interaction (WP2) ----
    Interactable* MakeInteractable(const InteractableSettings& settings, std::unique_ptr<Animation> animation);
    Interactable* GetInteractable() const { return m_interactable.get(); }
    bool          IsInteractable() const  { return m_interactable != nullptr; }

private:
    std::unique_ptr<Interactable> m_interactable;
};
