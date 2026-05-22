#include "DxLib.h"
#include "KeyInput.h"
#include "SceneSky.h"
#include "PlayerType.h"
#include "EnemyType.h"
#include "StageGraphics.h"
#include "BattleSystem.h"

static const float SCREEN_W = 1280.0f;
static const float SCREEN_H = 720.0f;

SceneSky::SceneSky()
    : mPrevMouseLeftDown(false)
    , mMeleeTimer(0)
    , CooldownTimer(0)
    , mRightTarget(
        StageTargetType::Right,
        1180.0f,
        static_cast<float>(StageGraphics::GetGroundSurfaceY()),
        8000,
        55,
        90)

    , mLeftTarget(
        StageTargetType::Left,
        100.0f,
        static_cast<float>(StageGraphics::GetGroundSurfaceY()),
        8000,
        55,
        90)
{
    const float groundY =static_cast<float>(StageGraphics::GetGroundSurfaceY());
    // �G
    mEnemies.push_back(Enemy(EnemyType::Falcon,1100.0f,groundY));
}

SceneName SceneSky::Update()
{
    // --- �ǉ��F���t���[���N�[���^�C�������炷 ---
    if (CooldownTimer > 0)
    {
        CooldownTimer--;
    }

    // ���j�b�g����
    if (CooldownTimer <= 0)
    {
        if (CheckHitKeyDown(KEY_INPUT_1))
        {
            SpawnPlayer(PlayerType::Pigeon);
            CooldownTimer = 90; //�N�[���^�C����3�b�ɐݒ�
        }

        if (CheckHitKey(KEY_INPUT_2))
        {
            SpawnPlayer(PlayerType::Chun);
            CooldownTimer = 60; //�N�[���^�C����3�b�ɐݒ�
        }

        if (CheckHitKey(KEY_INPUT_3))
        {
            //SpawnPlayer(PlayerType::Pigeon);
            CooldownTimer = 90; //�N�[���^�C����3�b�ɐݒ�
        }
    }

    //�S�v���C���[�E�G�̈ړ��Ɛ퓬�̍X�V
    bool playerDead =
        BattleSystem::UpdateMovementAndMelee(
            mPlayers,
            mEnemies,
            mRightTarget,
            mLeftTarget,
            mMeleeTimer);

    // HP��0�ɂȂ����v���C���[�����X�g���犮�S�ɍ폜����
    for (int i = static_cast<int>(mPlayers.size()) - 1; i >= 0; --i)
    {
        if (mPlayers[i].GetHp() <= 0) // ����IsAlive()������� !mPlayers[i].IsAlive() �ł���
        {
            mPlayers.erase(mPlayers.begin() + i);
        }
    }

    //�v���C���[�̃^���[����ꂽ��Lose�ɂ���
    if (!mLeftTarget.IsAlive())
    {
        return SceneName::Lose;
    }

    // ���������F�G�̃^���[����ꂽ��Win�ɂ���
    if (!mRightTarget.IsAlive())
    {
        return SceneName::Win;
    }

    return SceneName::None;
}

void SceneSky::SpawnPlayer(PlayerType type)
{
    //プレイヤー側は最大で5体まで
    if (mPlayers.size() >= 5)
    {
        return;
    }

    const float groundY =
        static_cast<float>(StageGraphics::GetGroundSurfaceY());

    mPlayers.push_back(
        Player(
            type,
            250.0f,
            groundY));
}

void SceneSky::DrawEnemies() const
{
    for (size_t i = 0; i < mEnemies.size(); ++i)
    {
        mEnemies[i].Draw();
    }
}

void SceneSky::Draw()
{
    StageGraphics::DrawStage(StageKind::Sky);

    mLeftTarget.Draw();

    mRightTarget.Draw();

    DrawEnemies();

    // �S�v���C���[�`��
    for (size_t i = 0; i < mPlayers.size(); ++i)
    {
        mPlayers[i].Draw();
    }

    DrawFormatString(
        20,
        20,
        GetColor(255, 255, 255),
        "Sky Stage");

    DrawFormatString(
        20,
        50,
        GetColor(255, 200, 100),
        "Enemy Base HP : %d / %d",
        mRightTarget.GetHp(),
        mRightTarget.GetMaxHp());

    DrawFormatString(
        20,
        80,
        GetColor(120, 180, 255),
        "Player Count : %d",
        static_cast<int>(mPlayers.size()));
}