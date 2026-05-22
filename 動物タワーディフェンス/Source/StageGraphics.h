#pragma once

// ============================================================
// StageGraphics.h … 戦闘マップの背景・地面の描画
// ============================================================
// 画面中央(360)より少し下の Y=420 を「地面の表面」にします。
// ============================================================

enum class StageKind {
    Ground,  // 地上マップ
    Sea,     // 海マップ
    Sky,     // 空マップ
};

class StageGraphics {
public:
    static void LoadAll();
    static void ReleaseAll();

    // 背景＋地面をまとめて描画（各シーンの Draw 先頭で呼ぶ）
    static void DrawStage(StageKind kind);

    // キャラ・敵の足元に合わせる Y 座標（円・画像の中心）
    static int GetGroundSurfaceY();

private:
    static int sGroundHandle[3];
    static bool sInitialized;

    static void DrawBackground(StageKind kind);
    static void DrawGroundStrip(StageKind kind);
    static int LoadGroundImage(StageKind kind, const char* pathPrimary, const char* pathAlt);
    static int CreatePlaceholderGround(StageKind kind);
};
