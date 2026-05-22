#include "DxLib.h"
#include "Enemy.h"
#include "EnemyGraphics.h"
#include "StageGraphics.h"

static const int SCREEN_W = 1280;
static const int SCREEN_H = 720;

Enemy::Enemy()
    : mX(1000.0f)
    , mY(SCREEN_H / 2.0f)
    , mRadius(28)
    , mHp(1)
    , mType(EnemyType::Elephant)
    , mIsStopped(false)
{
    mRadius = EnemyGraphics::GetHitRadius(mType);
}

Enemy::Enemy(EnemyType type, float startX, float startY)
    : mX(startX)
    , mY(startY)
    , mRadius(EnemyGraphics::GetHitRadius(type))
    , mType(type)
    , mIsStopped(false)
{
    const EnemyStats& stats = GetEnemyStats(type);
    mHp = stats.MaxHp;
}

void Enemy::SetStopped(bool stopped) {
    mIsStopped = stopped;
}

void Enemy::SetType(EnemyType type) {
    mType = type;
    mRadius = EnemyGraphics::GetHitRadius(type);
    const EnemyStats& stats = GetEnemyStats(type);
    mHp = stats.MaxHp;
}

void Enemy::Update() {
    if (!IsAlive()) return;
    if (mIsStopped) return;

    const EnemyStats& stats = GetEnemyStats(mType);
    mX -= stats.moveSpeed;

    // 地面の上を進む（Y は地面の表面に固定）
    mY = static_cast<float>(StageGraphics::GetGroundSurfaceY());
}

bool Enemy::TakeDamage(int damage) {
    if (!IsAlive()) return false;

    mHp -= damage;
    if (mHp <= 0) {
        mHp = 0;
        return true;
    }
    return false;
}

void Enemy::Draw() const {
    if (!IsAlive()) return;

    // 画像で描画（EnemyGraphics が LoadGraph した画像を使用）
    if (EnemyGraphics::IsLoaded(mType)) {
        EnemyGraphics::Draw(mType, mX, mY);
    } else {
        // 画像未読込時のフォールバック（円）
        DrawCircle(static_cast<int>(mX), static_cast<int>(mY), mRadius, GetColor(255, 80, 80), TRUE);
    }

    const EnemyStats& stats = GetEnemyStats(mType);
    int barW = 50;
    int barH = 6;
    int barX = static_cast<int>(mX) - barW / 2;
    int barY = static_cast<int>(mY) - mRadius - 12;
    DrawBox(barX, barY, barX + barW, barY + barH, GetColor(60, 60, 60), TRUE);
    if (stats.MaxHp > 0) {
        int fillW = barW * mHp / stats.MaxHp;
        DrawBox(barX, barY, barX + fillW, barY + barH, GetColor(220, 50, 50), TRUE);
    }
}
