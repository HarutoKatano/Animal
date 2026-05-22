#pragma once
#include "Scene.h"

class SceneManager {
private:
    Scene* mCurrentScene; // 現在実行中のシーン

public:
    SceneManager();
    ~SceneManager();

    void Update(); // 毎フレームの更新
    void Draw();   // 毎フレームの描画

private:
    // シーンを切り替える内部関数
    void ChangeScene(SceneName nextScene);
};