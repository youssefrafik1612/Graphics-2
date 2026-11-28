#pragma once
// =====================================================================
//  BackstageScene.h  -  Scene 2: the performers' dressing room behind the stage.
//  Owner: WP4 (Circus Scenes & Audio)
// =====================================================================
#include "scene/Scene.h"

class BackstageScene : public Scene
{
public:
    void Load(ResourceManager& resources) override;
    void Update(float dt, float timeSeconds) override;
    void OnEnter() override;
};
