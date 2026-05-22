#pragma once

#include "EnemyType.h"

// ============================================================
// Enemy.h … 敵1体分のクラス
// ============================================================

class Enemy {
public:
    Enemy();
    Enemy(EnemyType type, float startX, float startY);

    void Update();
    void Draw() const;

    void SetStopped(bool stopped);
    bool IsStopped() const { return mIsStopped; }

    void SetType(EnemyType type);
    EnemyType GetType() const { return mType; }

    float GetX() const { return mX; }
    float GetY() const { return mY; }
    int   GetHp() const { return mHp; }
    int   GetRadius() const { return mRadius; }

    // 弾が当たったときに呼ぶ（true = 撃破）
    bool TakeDamage(int damage);

    bool IsAlive() const { return mHp > 0; }

private:
    float mX;
    float mY;
    int   mRadius;
    int   mHp;
    EnemyType mType;
    bool mIsStopped;
};
