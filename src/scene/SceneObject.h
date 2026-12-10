#pragma once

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
    Model*       model = nullptr;
    Transform    transform;
    glm::vec3    pivot{0.0f};
    glm::vec3    modelOffset{0.0f};
    AnimState    interactionAnim;
    AnimState    horrorAnim;
    glm::vec4    tint{1.0f};
    glm::vec3    emissive{0.0f};
    float        highlight = 0.0f;
    float        shininess = 32.0f;
    unsigned int overrideTexture = 0;
    bool         visible = true;
    bool         countsAsImportedModel = true;
    float        collisionRadius = 0.0f;
    unsigned int hiddenInViews = 0;
    std::string  onlyPart;
    std::string  hidePart;
    const SceneObject* followHorrorOf = nullptr;

    explicit SceneObject(std::string name = "", Model* model = nullptr);
    ~SceneObject();
    SceneObject(const SceneObject&) = delete;
    SceneObject& operator=(const SceneObject&) = delete;

    glm::mat4 GetModelMatrix() const;
    glm::vec3 GetWorldCenter() const;
    float     GetWorldHeight() const;
    float     GetWorldRadius() const;

    glm::vec3 ModelToObjectSpace(const glm::vec3& p) const { return transform.scale * (p + modelOffset); }

    SceneObject& FitToHeight(float height);

    SceneObject& FitToLargestSide(float size);

    SceneObject& FitInside(const glm::vec3& size);

    SceneObject& CenterOnFloor();

    SceneObject& At(float x, float y, float z) { transform.position = glm::vec3(x, y, z); return *this; }
    SceneObject& RotateY(float degrees)        { transform.rotationDeg.y = degrees; return *this; }
    SceneObject& UseTexture(unsigned int tex)  { overrideTexture = tex; return *this; }
    SceneObject& Solid(float radius)           { collisionRadius = radius; return *this; }
    SceneObject& Glow(float r, float g, float b) { emissive = glm::vec3(r, g, b); return *this; }

    void HideInView(ViewMode mode)        { hiddenInViews |= ViewBit(mode); }
    bool IsHiddenIn(ViewMode mode) const  { return (hiddenInViews & ViewBit(mode)) != 0; }

    void Draw(const Shader& shader) const;

    Interactable* MakeInteractable(const InteractableSettings& settings, std::unique_ptr<Animation> animation);
    Interactable* GetInteractable() const { return m_interactable.get(); }
    bool          IsInteractable() const  { return m_interactable != nullptr; }

private:
    std::unique_ptr<Interactable> m_interactable;
};
