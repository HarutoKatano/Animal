#pragma once
#include "Player.h"
#include "Enemy.h"
#include "StageTarget.h"
#include "Bullet.h"

#include <vector>

class BattleSystem
{
public:

    static bool UpdateMovementAndMelee(
        std::vector<Player>& players,
        std::vector<Enemy>& enemies,
        StageTarget& mRightTarget,
        StageTarget& mLeftTarget,
        int& meleeTimer);

    static bool IsPlayerInCombat(
        const std::vector<Player>& players,
        const std::vector<Enemy>& enemies,
        const StageTarget& target);

    // �e �� ���_
    static void CheckBulletsHitTarget(
        std::vector<Bullet>& bullets,
        StageTarget& target);

private:

    static const int MELEE_INTERVAL_FRAMES = 30;

    // �~���m�����蔻��
    static bool IsColliding(
        float ax,
        float ay,
        int ar,
        float bx,
        float by,
        int br);

    // �ڐG���Ă���G��T��
    static int FindContactEnemyIndex(
        const Player& player,
        const std::vector<Enemy>& enemies);
};
