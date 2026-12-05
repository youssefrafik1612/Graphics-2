#include "scene/SceneObject.h"

#include "interaction/Animation.h"
#include "interaction/Interactable.h"
#include "render/Model.h"
#include "render/Shader.h"

#include <algorithm>
#include <utility>

namespace
{
    glm::mat4 RotateYXZ(glm::mat4 m, const glm::vec3& deg)
    {
        m = glm::rotate(m, glm::radians(deg.y), glm::vec3(0.0f, 1.0f, 0.0f));
        m = glm::rotate(m, glm::radians(deg.x), glm::vec3(1.0f, 0.0f, 0.0f));
        m = glm::rotate(m, glm::radians(deg.z), glm::vec3(0.0f, 0.0f, 1.0f));
        return m;
    }
}

SceneObject::SceneObject(std::string objectName, Model* objectModel)
    : name(std::move(objectName)), model(objectModel)
{
}

SceneObject::~SceneObject() = default;

glm::mat4 SceneObject::GetModelMatrix() const
{
    // Parts of one object (a statue's head, wardrobe doors) move with that object's horror layer.
    const AnimState& horror = followHorrorOf ? followHorrorOf->horrorAnim : horrorAnim;
    const glm::vec3 animOffset = interactionAnim.offset + horror.offset;
    const glm::vec3 animRot    = interactionAnim.rotationDeg + horror.rotationDeg;
    const glm::vec3 animScale  = interactionAnim.scale * horror.scale;

    // Bounding-box centre in scaled object space: anim scaling happens around it.
    const glm::vec3 boundsCenter = model ? model->BoundsCenter() : glm::vec3(0.0f);
    const glm::vec3 c = transform.scale * (boundsCenter + modelOffset);

    glm::mat4 m(1.0f);
    m = glm::translate(m, transform.position + animOffset);
    m = RotateYXZ(m, transform.rotationDeg);
    m = glm::translate(m, pivot);
    m = RotateYXZ(m, animRot);
    m = glm::translate(m, -pivot);
    m = glm::translate(m, c);
    m = glm::scale(m, animScale);
    m = glm::translate(m, -c);
    m = glm::scale(m, transform.scale);
    m = glm::translate(m, modelOffset);
    return m;
}

glm::vec3 SceneObject::GetWorldCenter() const
{
    if (!model) return transform.position;
    return glm::vec3(GetModelMatrix() * glm::vec4(model->BoundsCenter(), 1.0f));
}

float SceneObject::GetWorldHeight() const
{
    return model ? model->BoundsSize().y * transform.scale.y : 0.0f;
}

float SceneObject::GetWorldRadius() const
{
    if (!model) return 0.0f;
    const glm::vec3 s = model->BoundsSize() * transform.scale;
    return 0.5f * std::max(s.x, s.z);
}

SceneObject& SceneObject::CenterOnFloor()
{
    if (!model) return *this;
    const glm::vec3 c = model->BoundsCenter();
    modelOffset = glm::vec3(-c.x, -model->BoundsMin().y, -c.z);
    return *this;
}

SceneObject& SceneObject::FitToHeight(float height)
{
    if (!model) return *this;
    const float h = model->BoundsSize().y;
    if (h > 1e-6f) transform.scale = glm::vec3(height / h);
    return CenterOnFloor();
}

SceneObject& SceneObject::FitToLargestSide(float size)
{
    if (!model) return *this;
    const glm::vec3 s = model->BoundsSize();
    const float largest = std::max(s.x, std::max(s.y, s.z));
    if (largest > 1e-6f) transform.scale = glm::vec3(size / largest);
    return CenterOnFloor();
}

SceneObject& SceneObject::FitInside(const glm::vec3& size)
{
    if (!model) return *this;
    const glm::vec3 s = model->BoundsSize();
    float k = 1e30f;
    if (s.x > 1e-6f) k = std::min(k, size.x / s.x);
    if (s.y > 1e-6f) k = std::min(k, size.y / s.y);
    if (s.z > 1e-6f) k = std::min(k, size.z / s.z);
    if (k < 1e29f) transform.scale = glm::vec3(k);
    return CenterOnFloor();
}

void SceneObject::Draw(const Shader& shader) const
{
    if (!visible || !model) return;
    shader.setMat4("model", GetModelMatrix());
    const AnimState& horror = followHorrorOf ? followHorrorOf->horrorAnim : horrorAnim;
    shader.setVec4("objectTint", tint * interactionAnim.tint * horror.tint);
    shader.setVec3("emissive", emissive);
    shader.setFloat("highlight", highlight);
    shader.setFloat("material.shininess", shininess);
    model->Draw(shader, overrideTexture, onlyPart, hidePart);
}

Interactable* SceneObject::MakeInteractable(const InteractableSettings& settings, std::unique_ptr<Animation> animation)
{
    m_interactable.reset(new Interactable(settings, std::move(animation)));
    return m_interactable.get();
}
