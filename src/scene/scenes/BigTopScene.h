#pragma once
// =====================================================================
//  BigTopScene.h  -  Scene 1: the abandoned circus tent (the ring + stage).
//  Owner: WP4 (Circus Scenes & Audio)
// =====================================================================
#include "scene/Scene.h"

class BigTopScene : public Scene
{
public:
    void Load(ResourceManager& resources) override;
    void Update(float dt, float timeSeconds) override;
    void OnEnter() override;
};
