#pragma once

#include "Scene.h"
#include "Player.h"
#include "Enemy.h"
#include "StageTarget.h"
#include "Bullet.h"
#include <vector>

class SceneGround : public Scene {
public:
    SceneGround();
    virtual ~SceneGround() override {}

    virtual SceneName Update() override;
    virtual void Draw() override;

    void SpawnPlayer(PlayerType type);

private:
    std::vector<Player> mPlayers;
    std::vector<Enemy> mEnemies;
    StageTarget mRightTarget;
    StageTarget mLeftTarget;
    bool mPrevMouseLeftDown;
    int  mMeleeTimer;
	int CooldownTimer;

    void TryShoot();
    void UpdateBullets();
    void DrawEnemies() const;
};
