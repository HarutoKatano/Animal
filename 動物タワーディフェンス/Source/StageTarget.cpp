#define NOMINMAX
#include "DxLib.h"
#include "StageTarget.h"
#include <algorithm>

StageTarget::StageTarget(StageTargetType type,float centerX, float centerY, int maxHp, int halfWidth, int halfHeight)
	:mType(type)
    , mX(centerX)
    , mY(centerY)
    , mHalfW(halfWidth)
    , mHalfH(halfHeight)
    , mHp(maxHp)
    , mMaxHp(maxHp)
{
}

bool StageTarget::TakeDamage(int damage)
{
    if (!IsAlive()) return false;

    mHp -= damage;
    if (mHp <= 0) {
        mHp = 0;
        return true;
    }
    return false;
}

bool StageTarget::IsCollidingCircle(float cx, float cy, int radius) const
{
    if (!IsAlive()) return false;

    float left = mX - static_cast<float>(mHalfW);
    float right = mX + static_cast<float>(mHalfW);
    float top = mY - static_cast<float>(mHalfH);
    float bottom = mY + static_cast<float>(mHalfH);

    float closestX = std::max(left, std::min(cx, right));
    float closestY = std::max(top, std::min(cy, bottom));

    float dx = cx - closestX;
    float dy = cy - closestY;
    float r = static_cast<float>(radius);
    return (dx * dx + dy * dy) <= (r * r);
}

bool StageTarget::IsCollidingBullet(const Bullet& bullet) const
{
    return IsCollidingCircle(bullet.x, bullet.y, bullet.radius);
}

void StageTarget::Draw() const
{
    if (!IsAlive()) return;

    int left = static_cast<int>(mX) - mHalfW;
    int top = static_cast<int>(mY) - mHalfH;
    int right = static_cast<int>(mX) + mHalfW;
    int bottom = static_cast<int>(mY) + mHalfH;

    int bodyColor;
    int frameColor;

    if (mType == StageTargetType::Left)
    {
        // �G��
        bodyColor = GetColor(180, 80, 80);
        frameColor = GetColor(255, 180, 180);
    }
    else
    {
        // �v���C���[��
        bodyColor = GetColor(80, 120, 220);
        frameColor = GetColor(180, 220, 255);
    }

    DrawBox(left, top, right, bottom, bodyColor, TRUE);
    DrawBox(left, top, right, bottom, frameColor, FALSE);

    int barW = mHalfW * 2;
    int barH = 8;
    int barX = left;
    int barY = top - 16;
    DrawBox(barX, barY, barX + barW, barY + barH, GetColor(40, 40, 40), TRUE);
    if (mMaxHp > 0) {
        int fillW = barW * mHp / mMaxHp;
        DrawBox(barX, barY, barX + fillW, barY + barH, GetColor(255, 60, 60), TRUE);
    }

    if (mType == StageTargetType::Left)
    {
        DrawFormatString(
            left,
            top + 10,
            GetColor(255, 255, 255),
            "PLAYER BASE"
        );
    }
    else
    {
        DrawFormatString(
            left,
            top + 10,
            GetColor(255, 255, 255),
            "ENEMY BASE"
        );
    }
    DrawFormatString(left, top + 28, GetColor(255, 220, 180), "HP %d / %d", mHp, mMaxHp);
}
