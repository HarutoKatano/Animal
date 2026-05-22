#pragma once
#include "Scene.h"

class SceneLose : public Scene {
public:
    virtual SceneName Update() override;
    virtual void Draw() override;
};

