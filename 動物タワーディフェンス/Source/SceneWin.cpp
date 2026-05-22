#include "DxLib.h"
#include "SceneWin.h"

SceneName SceneWin::Update() 
{
    
    int MouseInput;
    MouseInput = GetMouseInput();

    // 左クリックでタイトルへ戻る
    if (MouseInput &&MOUSE_INPUT_LEFT)
    {
        return SceneName::Title;
    }
    return SceneName::None;
}

void SceneWin::Draw() {
    DrawString(500, 300, "勝利！", GetColor(255, 255, 0));
    DrawString(480, 400, "左クリックでタイトル画面に戻るよ", GetColor(255, 255, 255));
}