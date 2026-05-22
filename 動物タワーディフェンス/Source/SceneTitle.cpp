#include "DxLib.h"
#include "SceneTitle.h"

SceneTitle::SceneTitle() {}
SceneTitle::~SceneTitle() {}

SceneName SceneTitle::Update() 
{
    // 左クリックが押されたら
    int MouseInput;
    MouseInput = GetMouseInput();

    // 左クリックでマップ選択へ
    if (MouseInput && MOUSE_INPUT_LEFT)
    {
        return SceneName::MapSelect;
    }
    return SceneName::None;
}

void SceneTitle::Draw()
{
    DrawString(500, 300, "TITLE SCREEN", GetColor(255, 255, 255));
    DrawString(480, 400, "左クリックでマップ選択へ", GetColor(200, 200, 200));
}