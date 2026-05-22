#include "DxLib.h"
#include "KeyInput.h"
#include "SceneGround.h"
#include "PlayerType.h"
#include "EnemyType.h"
#include "StageGraphics.h"
#include "BattleSystem.h"

static const float SCREEN_W = 1280.0f;
static const float SCREEN_H = 720.0f;

SceneGround::SceneGround()
    : mPrevMouseLeftDown(false)
    , mMeleeTimer(0)
	, CooldownTimer(0)
    , mRightTarget(StageTargetType::Right,1180.0f,static_cast<float>(StageGraphics::GetGroundSurfaceY()),2000,55,90)
    , mLeftTarget(StageTargetType::Left,100.0f,static_cast<float>(StageGraphics::GetGroundSurfaceY()),2000,55,90)
{
    const float groundY =
        static_cast<float>(StageGraphics::GetGroundSurfaceY());

    // �G����
    mEnemies.push_back(
        Enemy(EnemyType::Elephant,1050.0f,groundY));
}

SceneName SceneGround::Update()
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
            SpawnPlayer(PlayerType::Sloth);
			CooldownTimer = 90; //クールタイムを設定
        }

        if (CheckHitKey(KEY_INPUT_2))
        {
            SpawnPlayer(PlayerType::Hamster);
            CooldownTimer = 60;
        }

        if (CheckHitKey(KEY_INPUT_3))
        {
            //SpawnPlayer(PlayerType::Pigeon);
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

    for (int i = static_cast<int>(mPlayers.size()) - 1; i >= 0; --i)
    {
		if (mPlayers[i].GetHp() <= 0) // プレイヤーのHPが0以下なら
        {
			// プレイヤーを削除
            mPlayers.erase(mPlayers.begin() + i);
        }
    }

	//プレイヤー側の拠点が破壊されたら
    if (!mLeftTarget.IsAlive())
    {
        //負け
        return SceneName::Lose;
    }

	// 敵の拠点を破壊したら「
    if (!mRightTarget.IsAlive())
    {
        //勝ち
        return SceneName::Win;
    }

    return SceneName::None;
}

void SceneGround::SpawnPlayer(PlayerType type)
{
    //プレイヤー側は最大で5体まで
    if (mPlayers.size() >= 5)
    {
        return;
    }

    const float groundY =
        static_cast<float>(StageGraphics::GetGroundSurfaceY());

    Player p(type, 250.0f, groundY);

    mPlayers.push_back(p);
}

void SceneGround::DrawEnemies() const
{
    for (size_t i = 0; i < mEnemies.size(); ++i)
    {
        mEnemies[i].Draw();
    }
}

void SceneGround::Draw()
{
    StageGraphics::DrawStage(StageKind::Ground);

    // ���_
    mLeftTarget.Draw();
    mRightTarget.Draw();

    // �G
    DrawEnemies();

    // �v���C���[�S��
    for (size_t i = 0; i < mPlayers.size(); ++i)
    {
        mPlayers[i].Draw();
    }

    DrawFormatString(
        20,
        20,
        GetColor(255, 255, 255),
        "1:Sloth  2:Seahorse  3:Pigeon");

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