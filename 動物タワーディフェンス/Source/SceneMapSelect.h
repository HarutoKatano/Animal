#pragma once
#include "Scene.h"

class SceneMapSelect : public Scene {
public:
	SceneMapSelect();
	~SceneMapSelect();

    virtual SceneName Update() override;
    virtual void Draw() override;

private:
	int mSelectImageHandle = -1; 

};
