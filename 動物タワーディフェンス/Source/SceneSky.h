#pragma once

#include "Scene.h"
#include "Player.h"
#include "Enemy.h"
#include "StageTarget.h"
#include "Bullet.h"
#include <vector>

class SceneSky : public Scene {
public:
    SceneSky();
    virtual ~SceneSky() override {}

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

    void DrawEnemies() const;
};
