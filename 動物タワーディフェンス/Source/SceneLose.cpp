#include "DxLib.h"
#include "SceneLose.h"

SceneName SceneLose::Update()
{

    int MouseInput;
    MouseInput = GetMouseInput();

    // 左クリックでタイトルへ戻る
    if (MouseInput && MOUSE_INPUT_LEFT)
    {
        return SceneName::Title;
    }
    return SceneName::None;
}

void SceneLose::Draw() {
    DrawString(500, 300, "おしかったね...", GetColor(255, 255, 0));
    DrawString(480, 400, "左クリックでタイトル画面に戻るよ", GetColor(255, 255, 255));
}