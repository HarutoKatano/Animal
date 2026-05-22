#pragma once

#include "Bullet.h"

enum class StageTargetType
{
	Right, // 画面右端の建物
	Left, // 画面左端の建物
};

class StageTarget {
public:
    StageTarget(StageTargetType type,float centerX, float centerY, int maxHp, int halfWidth, int halfHeight);

    void Draw() const;

    bool TakeDamage(int damage);
    bool IsAlive() const { return mHp > 0; }

    int GetHp() const { return mHp; }
    int GetMaxHp() const { return mMaxHp; }

    float GetX() const { return mX; }
    float GetY() const { return mY; }

	StageTargetType GetType() const { return mType; }

    // 円（プレイヤー・弾）との当たり判定
    bool IsCollidingCircle(float cx, float cy, int radius) const;
    bool IsCollidingBullet(const Bullet& bullet) const;

private:
	StageTargetType mType;

    float mX;
    float mY;
    int   mHalfW;
    int   mHalfH;
    int   mHp;
    int   mMaxHp;
};
