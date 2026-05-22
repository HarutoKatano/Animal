#pragma once

#include "Scene.h"
#include "Player.h"
#include "Enemy.h"
#include "StageTarget.h"
#include "Bullet.h"
#include <vector>

class SceneSea : public Scene {
public:
    SceneSea();
    virtual ~SceneSea() override {}

    virtual SceneName Update() override;
    virtual void Draw() override;

    void SpawnPlayer(PlayerType type);

private:
    std::vector<Player> mPlayers;
    std::vector<Enemy> mEnemies;
    StageTarget mRightTarget;
    StageTarget mLeftTarget;
    std::vector<Bullet> mBullets;
    bool mPrevMouseLeftDown;
    int  mMeleeTimer;
    int CooldownTimer;

    void TryShoot();
    void DrawEnemies() const;
};
