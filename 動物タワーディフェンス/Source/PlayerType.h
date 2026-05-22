#pragma once

// ============================================================
// PlayerType.h … プレイヤー（操作キャラ）の種類とステータス
// ============================================================

enum class PlayerType {
    Sloth    = 0,  // ナマケモノ … 遅いが攻撃力が高い
	Hamster = 1,  // ハムスター … バランス型
    Seahorse = 2,  // タツノオトシゴ … バランス型
	Ashika = 3,  // アシカ … 移動が速いが攻撃は弱め
    Pigeon   = 4,  // ハト … 移動が速いが攻撃は弱め
	Chun = 5,  // スズメ … 移動が速いが攻撃は弱め
    Count
};

struct PlayerStats {
    const char* name;
	int 	   hp;
	int 	 MaxHp;
    float       moveSpeed;
    int         attackPower;
};

inline const PlayerStats PLAYER_TABLE[] = {
    { "Sloth", 150,150,1.5f, 15 },
    { "Hamster", 100,100,5.0f, 8 },
    { "SeaHorse",   120,120,5.0f, 10 },
    { "Ashika",   210,210,3.5f, 25 },
    { "Pigeon",   120,120,3.0f, 15 },
    { "Chun",   80,80,5.0f, 10 },
};

inline int PlayerTypeToIndex(PlayerType type) {
    int index = static_cast<int>(type);
    if (index < 0 || index >= static_cast<int>(PlayerType::Count)) {
        return 0;
    }
    return index;
}

inline const PlayerStats& GetPlayerStats(PlayerType type) {
    return PLAYER_TABLE[PlayerTypeToIndex(type)];
}
