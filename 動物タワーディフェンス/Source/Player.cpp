#include "DxLib.h"
#include "Player.h"
#include "StageGraphics.h"
#include "PlayerGraphics.h"
#include "PlayerType.h"

static const int SCREEN_W = 1280;

Player::Player(PlayerType type,float startX,float startY)
    : mType(type)
    , mX(startX)
    , mY(startY)
    , mRadius(24)
    , mHp(100)
    , mMaxHp(100)
    , mIsInMelee(false)
{
    // タイプに応じたステータス（最大HPや半径）を反映させる
    const PlayerStats& stats = GetPlayerStats(type);
    mMaxHp = stats.MaxHp;
    mHp = stats.MaxHp;
}

void Player::SetCharacter(PlayerType type) {
    mType = type;
}

void Player::Update() {
    // 移動・近接は BattleSystem が担当
    ClampToScreen();
}

void Player::MoveRight() {
    const PlayerStats& stats = GetPlayerStats(mType);

    mX += stats.moveSpeed;
    mIsInMelee = false;

    ClampToScreen();
}

void Player::TakeDamage(int damage) {
    if (!IsAlive()) return;

    mHp -= damage;

    if (mHp < 0) {
        mHp = 0;
    }
}

void Player::SetInMelee(bool inMelee) {
    mIsInMelee = inMelee;
}

void Player::ClampToScreen() {
    float groundY = static_cast<float>(StageGraphics::GetGroundSurfaceY());

    if (mX < mRadius) {
        mX = static_cast<float>(mRadius);
    }

    if (mX > SCREEN_W - mRadius) {
        mX = static_cast<float>(SCREEN_W - mRadius);
    }

    if (mY < groundY - 150.0f) {
        mY = groundY - 150.0f;
    }

    if (mY > groundY) {
        mY = groundY;
    }
}

Bullet Player::CreateBullet() const {
    const PlayerStats& stats = GetPlayerStats(mType);

    Bullet bullet{};

    bullet.x = mX + static_cast<float>(mRadius) + 8.0f;
    bullet.y = mY;

    bullet.speedX = 12.0f;
    bullet.speedY = 0.0f;

    bullet.damage = stats.attackPower;
    bullet.radius = 8;

    return bullet;
}

void Player::Draw() const
{
	//HPが0以下なら描画しない
    if (!IsAlive()) {
        return;
    }

    // 画像が読み込まれていれば画像描画
    if (PlayerGraphics::IsLoaded(mType)) {
        PlayerGraphics::Draw(mType, mX, mY);
    }
    else {
        // フォールバック（円）
        int color = GetColor(255, 255, 255);

        switch (mType) {
        case PlayerType::Sloth:
            color = GetColor(140, 110, 80);
            break;

        case PlayerType::Seahorse:
            color = GetColor(80, 200, 200);
            break;

        case PlayerType::Pigeon:
            color = GetColor(200, 200, 210);
            break;

        default:
            break;
        }

        if (mIsInMelee) {
            color = GetColor(255, 200, 100);
        }

        DrawCircle(
            static_cast<int>(mX),
            static_cast<int>(mY),
            mRadius,
            color,
            TRUE
        );
    }

    // HPバー
    int barW = 50;
    int barH = 6;

    int barX = static_cast<int>(mX) - barW / 2;
    int barY = static_cast<int>(mY) - mRadius - 12;

    DrawBox(
        barX,
        barY,
        barX + barW,
        barY + barH,
        GetColor(40, 40, 40),
        TRUE
    );

    if (mMaxHp > 0) {
        int fillW = barW * mHp / mMaxHp;

        DrawBox(
            barX,
            barY,
            barX + fillW,
            barY + barH,
            GetColor(80, 220, 80),
            TRUE
        );
    }
}