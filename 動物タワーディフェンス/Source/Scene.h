#pragma once

// シーンの名前を列挙型で定義しておきます
enum class SceneName {
    Title,      // タイトル
    MapSelect,  // マップ選択
    Ground,     //地上
    Sky,     // 空
    Sea,     // 海
    Win,     // 勝ち
    Lose,     // 負け
    None        // 遷移なし
};

// 全てのシーンが共通して持つ機能（インターフェース）
class Scene {
public:
    virtual ~Scene() {} // 継承するのでデストラクタを仮想関数にする

    // 更新処理：計算や入力を担当（戻り値で次のシーンを指定する）
    virtual SceneName Update() = 0;

    // 描画処理：画像や文字の表示を担当
    virtual void Draw() = 0;
};
