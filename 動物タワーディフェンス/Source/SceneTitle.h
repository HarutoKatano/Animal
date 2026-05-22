#pragma once
#include "Scene.h"

class SceneTitle : public Scene {
public:
    SceneTitle();
    virtual ~SceneTitle();
    virtual SceneName Update() override;
    virtual void Draw() override;
};