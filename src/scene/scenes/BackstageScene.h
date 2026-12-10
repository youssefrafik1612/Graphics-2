#pragma once

#include "scene/Scene.h"

class BackstageScene : public Scene
{
public:
    void Load(ResourceManager& resources) override;
    void Update(float dt, float timeSeconds) override;
    void OnEnter() override;
};
