#include "DxLib.h"
#include "KeyInput.h"
#include "SceneMapSelect.h"

SceneMapSelect::SceneMapSelect()
{
    //選択画面の画像を読み込む
    mSelectImageHandle = LoadGraph("Resource/MapSelect.png");
}

SceneMapSelect::~SceneMapSelect()
{
    //選択画面の画像を解放する
    if (mSelectImageHandle != -1) {
        DeleteGraph(mSelectImageHandle);
        mSelectImageHandle = -1;
    }
}

SceneName SceneMapSelect::Update()
{
    // Zキーでタイトル画面へ
    if (CheckHitKeyDown(KEY_INPUT_1)) return SceneName::Ground;
    if (CheckHitKeyDown(KEY_INPUT_2)) return SceneName::Sea;
    if (CheckHitKeyDown(KEY_INPUT_3)) return SceneName::Sky;
    if (CheckHitKeyDown(KEY_INPUT_X)) return SceneName::Title;
    return SceneName::None;
}

void SceneMapSelect::Draw()
{
    if (mSelectImageHandle != -1)
    {
        DrawGraph(0, 0, mSelectImageHandle, true);
    }
   
    DrawString(400, 400, "1で地上、2で海、3で空", GetColor(255, 255, 255));
}