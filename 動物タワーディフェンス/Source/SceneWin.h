#pragma once
#include "Scene.h"

class SceneWin : public Scene {
public:
    virtual SceneName Update() override;
    virtual void Draw() override;
};
