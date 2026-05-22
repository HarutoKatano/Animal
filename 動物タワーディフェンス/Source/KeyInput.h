#pragma once

#include "DxLib.h"

// ============================================================
// KeyInput.h … 「押した瞬間だけ」キーを検出するヘルパー
// ============================================================
// DXLib には CheckHitKey（押し続け）しか標準でありません。
// CheckHitKeyDown という名前の関数はライブラリ側に無いため、
// GetHitKeyStateAll を使って同じ動きをここで実装しています。
//
// 使い方（CheckHitKey と同じ書き方）:
//   if (CheckHitKeyDown(KEY_INPUT_Z)) { ... }
// ============================================================

// キーが「このフレームで押された瞬間」なら 1、それ以外は 0 を返す
inline int CheckHitKeyDown(int KeyCode)
{
    // 256個分のキー状態（0=未押下, 1=押した瞬間, 2以上=押し続け, -1=離した瞬間）
    static char keyState[256] = {};

    GetHitKeyStateAll(keyState);

    // 1 のときだけ「押した瞬間」
    if (keyState[KeyCode] == 1) {
        return 1;
    }
    return 0;
}
