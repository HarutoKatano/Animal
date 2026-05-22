#pragma once

#include "PlayerType.h"
#include "Bullet.h"

class Player
{
public:

    Player();

    Player(
        PlayerType type,
        float startX,
        float startY);

    void Update();

    void Draw() const;

    void SetCharacter(PlayerType type);

    void SetType(PlayerType type);

    PlayerType GetCharacter() const {
        return mType;
    }

    PlayerType GetType() const {
        return mType;
    }

    // 自動前進
    void MoveRight();

    Bullet CreateBullet() const;

    float GetX() const {
        return mX;
    }

    float GetY() const {
        return mY;
    }

    int GetRadius() const {
        return mRadius;
    }

    int GetHp() const {
        return mHp;
    }

    int GetMaxHp() const {
        return mMaxHp;
    }

    bool IsAlive() const {
        return mHp > 0;
    }

    bool IsInMelee() const {
        return mIsInMelee;
    }

    void TakeDamage(int damage);

    void SetInMelee(bool inMelee);

private:

    PlayerType mType;

    float mX;
    float mY;

    int mRadius;

    int mHp;
    int mMaxHp;

    bool mIsInMelee;

private:

    void ClampToScreen();
};