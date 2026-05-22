#pragma once

#include "PlayerType.h"

// ============================================================
// EnemyGraphics.h … 敵キャラ画像の読み込み・描画
// ============================================================
// DXLib の LoadGraph で画像を読み、DrawRotaGraph2 で表示します。
// 画像ファイルは exe と同じ階層の Resource/Enemy/ に置きます。
// ============================================================

class PlayerGraphics {
public:
    // ゲーム開始時に1回だけ呼ぶ（main.cpp から）
    static void LoadAll();

    // ゲーム終了前に1回だけ呼ぶ（main.cpp から）
    static void ReleaseAll();

    // 敵を画像で描画（中心座標 cx, cy）
    static void Draw(PlayerType type, float cx, float cy);

    // 当たり判定用の半径（画像サイズから自動計算）
    static int GetHitRadius(PlayerType type);

    // 画像が読み込めているか
    static bool IsLoaded(PlayerType type);

private:
    static int sGraphHandle[static_cast<int>(PlayerType::Count)];
    static int sWidth[static_cast<int>(PlayerType::Count)];
    static int sHeight[static_cast<int>(PlayerType::Count)];
    static bool sInitialized;

    static int LoadOne(PlayerType type);
    static int CreatePlaceholder(PlayerType type);
};

