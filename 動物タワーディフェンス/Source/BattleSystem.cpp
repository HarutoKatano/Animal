#include "DxLib.h"
#include "KeyInput.h"
#include "BattleSystem.h"
#include "PlayerType.h"
#include "EnemyType.h"
#include "StageTarget.h"

bool BattleSystem::IsColliding(
    float ax,
    float ay,
    int ar,
    float bx,
    float by,
    int br)
{
    float dx = ax - bx;
    float dy = ay - by;

    float reach = static_cast<float>(ar + br);

    return (dx * dx + dy * dy) <= (reach * reach);
}

int BattleSystem::FindContactEnemyIndex(
    const Player& player,
    const std::vector<Enemy>& enemies)
{
    for (size_t i = 0; i < enemies.size(); ++i)
    {
        if (!enemies[i].IsAlive())
        {
            continue;
        }

        if (IsColliding(
            player.GetX(),
            player.GetY(),
            player.GetRadius(),

            enemies[i].GetX(),
            enemies[i].GetY(),
            enemies[i].GetRadius()))
        {
            return static_cast<int>(i);
        }
    }

    return -1;
}

bool BattleSystem::IsPlayerInCombat(
    const std::vector<Player>& players,
    const std::vector<Enemy>& enemies,
    const StageTarget& target)
{
    for (size_t i = 0; i < players.size(); ++i)
    {
        const Player& player = players[i];

        if (!player.IsAlive())
        {
            continue;
        }

        if (FindContactEnemyIndex(player, enemies) >= 0)
        {
            return true;
        }

        if (target.IsAlive() &&
            target.IsCollidingCircle(
                player.GetX(),
                player.GetY(),
                player.GetRadius()))
        {
            return true;
        }
    }

    return false;
}

bool BattleSystem::UpdateMovementAndMelee(
    std::vector<Player>& players,
    std::vector<Enemy>& enemies,
    StageTarget& mRightTarget,
    StageTarget& mLeftTarget,
    int& meleeTimer)
{
    bool allDead = true;

    for (size_t pi = 0; pi < players.size(); ++pi)
    {
        Player& player = players[pi];

        if (!player.IsAlive())
        {
            continue;
        }

        allDead = false;

        int contactEnemy =
            FindContactEnemyIndex(player, enemies);

        bool contactTarget =
            mRightTarget.IsAlive() &&
            mRightTarget.IsCollidingCircle(
                player.GetX(),
                player.GetY(),
                player.GetRadius());

        // �G�ڐG
        if (contactEnemy >= 0)
        {
            player.SetInMelee(true);

            meleeTimer++;

            if (meleeTimer >= MELEE_INTERVAL_FRAMES)
            {
                Enemy& foe = enemies[contactEnemy];

                const PlayerStats& pStats =
                    GetPlayerStats(player.GetCharacter());

                const EnemyStats& eStats =
                    GetEnemyStats(foe.GetType());

                foe.TakeDamage(pStats.attackPower);

                player.TakeDamage(eStats.attackPower);

                meleeTimer = 0;
            }
        }

        // ���_�U��
        else if (contactTarget)
        {
            player.SetInMelee(true);

            meleeTimer++;

            if (meleeTimer >= MELEE_INTERVAL_FRAMES)
            {
                const PlayerStats& pStats =
                    GetPlayerStats(player.GetCharacter());

                mRightTarget.TakeDamage(pStats.attackPower);

                meleeTimer = 0;
            }
        }

        // �O�i
        else
        {
            player.SetInMelee(false);

            player.MoveRight();
        }
    }

    // �G�X�V
    for (size_t i = 0; i < enemies.size(); ++i)
    {
        enemies[i].SetStopped(false);
    }

    // 2. �����Ă���v���C���[�����[�v���A�ڐG���Ă���G�̑����~�߂�
    for (size_t pi = 0; pi < players.size(); ++pi)
    {
        if (!players[pi].IsAlive()) continue;

        int contactEnemy = FindContactEnemyIndex(players[pi], enemies);
        if (contactEnemy >= 0)
        {
            // �v���C���[�ƐڐG���Ă���G���~��Ԃɂ���
            enemies[contactEnemy].SetStopped(true);
        }
    }

    // 3. �ŏI�I�Ȉړ���~�t���O�����ɁA�G���X�V�i�ړ��Ȃǁj������
    for (size_t i = 0; i < enemies.size(); ++i)
    {
        if (!enemies[i].IsAlive()) continue;

        // �G���v���C���[���_�i�����j�ɐڐG���Ă��邩����
        bool contactLeftTarget =
            mLeftTarget.IsAlive() &&
            mLeftTarget.IsCollidingCircle(
                enemies[i].GetX(),
                enemies[i].GetY(),
                enemies[i].GetRadius());

        if (contactLeftTarget)
        {
            // ���_�ɐG��Ă���Ȃ瑫���~�߂�
            enemies[i].SetStopped(true);

            static int enemyTimer = 0;
            enemyTimer++;

            // enemytimer�������ɂȂ����u�Ԃɋ��_������
            if (enemyTimer >= MELEE_INTERVAL_FRAMES - 1)
            {
                const EnemyStats& eStats = GetEnemyStats(enemies[i].GetType());
                mLeftTarget.TakeDamage(eStats.attackPower);

                //�^�C�}�[��߂�
				enemyTimer = 0;
            }
        }
            enemies[i].Update(); // ������ mIsStopped �� true �Ȃ�O�i���Ȃ�
    }

    return allDead;
}

void BattleSystem::CheckBulletsHitTarget(std::vector<Bullet>& bullets, StageTarget& target)
{
    if (!target.IsAlive()) return;

    for (int i = static_cast<int>(bullets.size()) - 1; i >= 0; --i) {
        if (!target.IsCollidingBullet(bullets[i])) continue;

        target.TakeDamage(bullets[i].damage);
        bullets.erase(bullets.begin() + i);
    }
}
