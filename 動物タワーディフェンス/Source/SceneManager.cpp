#include "SceneManager.h"
#include "SceneTitle.h"
#include "SceneMapSelect.h"
#include "SceneGround.h"
#include "SceneSky.h"
#include "SceneSea.h"
#include "SceneWin.h"
#include "SceneLose.h"

SceneManager::SceneManager() {
    // 最初にタイトル画面を作成
    mCurrentScene = new SceneTitle();
}

SceneManager::~SceneManager() {
    // 最後に動的に確保したシーンを削除
    delete mCurrentScene;
}

void SceneManager::Update() {
    if (mCurrentScene == nullptr) return;

    // 現在のシーンを更新し、次のシーンの名前を受け取る
    SceneName next = mCurrentScene->Update();

    // もし「None」以外が返ってきたらシーンを切り替える
    if (next != SceneName::None) {
        ChangeScene(next);
    }
}

void SceneManager::Draw() {
    if (mCurrentScene == nullptr) return;
    mCurrentScene->Draw();
}

void SceneManager::ChangeScene(SceneName nextScene) {
    // 今のシーンを削除
    delete mCurrentScene;
    mCurrentScene = nullptr;

    // 指定された新しいシーンを作成
    switch (nextScene) {
    case SceneName::Title:     mCurrentScene = new SceneTitle();     break;
    case SceneName::MapSelect: mCurrentScene = new SceneMapSelect(); break;
    case SceneName::Ground:    mCurrentScene = new SceneGround();    break;
    case SceneName::Sky:       mCurrentScene = new SceneSky();       break;
    case SceneName::Sea:       mCurrentScene = new SceneSea();       break;
    case SceneName::Win:    mCurrentScene = new SceneWin();    break;
    case SceneName::Lose:    mCurrentScene = new SceneLose();    break;
    }
}