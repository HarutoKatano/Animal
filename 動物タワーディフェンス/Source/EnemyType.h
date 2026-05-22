#pragma once

// ============================================================
// EnemyType.h … 敵キャラの種類とステータス
// ============================================================

enum class EnemyType {
    Elephant = 0,  // ゾウ … 遅いが体力・攻撃が高め（今後HP拡張用）
    Orca     = 1,  // シャチ … バランス型
    Falcon   = 2,  // ハヤブサ … 速い
    Count
};

struct EnemyStats {
    const char* name;
    int 	   hp;           //初期HP
	int 	 MaxHp;          //最大HP
    float       moveSpeed;   // 左へ進む速さ
    int         attackPower; // 敵の攻撃力（将来タワー攻撃用）
};

inline const EnemyStats ENEMY_TABLE[] = {
    { "Elephant",500,500, 1.5f, 80},
    { "Orca", 300,300, 3.0f, 120},
    { "Falcon", 280,280, 6.0f,70},
};

inline int EnemyTypeToIndex(EnemyType type) {
    int index = static_cast<int>(type);
    if (index < 0 || index >= static_cast<int>(EnemyType::Count)) {
        return 0;
    }
    return index;
}

inline const EnemyStats& GetEnemyStats(EnemyType type) {
    return ENEMY_TABLE[EnemyTypeToIndex(type)];
}
