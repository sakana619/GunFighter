#include "Boss2StateShoot.h"
#include"../GameObject/Character/Enemy/Boss2/EnemyBoss2.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateBase.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateMachine.h"

#include<DxLib.h>
#include"../GameObject/Bullet/BulletData.h"
#include"../GameObject/Character/Player/Player.h"

namespace {
	//ステート変更時間
	constexpr float CHANGE_NEXTSTATE_TIME_SEC = 10.0f;

	constexpr BulletData BULLET_DATA{
		10,		//ダメージ
		300.0f,	//速度
		2.0f,	//拡大率
		Character::Type::Enemy	//使用者
	};

	//連射間隔
	constexpr float RAPID_FIRE_INTERVAL = 0.7f;
	//射撃待機時間
	constexpr float SHOOTING_COOLDOWN = 1.5f;

	//連射回数
	constexpr int RAPID_FIRE_COUNT = 3;

}

Boss2StateShoot::Boss2StateShoot(EnemyBoss2& owner, Boss2StateMachine& stateMachine) :
	Boss2StateBase(owner, stateMachine),
	m_shootTimer(0.0f),
	m_shootCount(0)
{
}

void Boss2StateShoot::Update(float deltaTime)
{
	//タイマーの加算
	m_elapsedTimeSec += deltaTime;
	m_shootTimer += deltaTime;

	//連射回数を超えたか判定
	if (m_shootCount >= RAPID_FIRE_COUNT) {
		//ステート変更の時間になっているかチェック
		if (m_elapsedTimeSec >= CHANGE_NEXTSTATE_TIME_SEC) {
			//ランダムな攻撃ステートに変更
			m_stateMachine.ChangeRandomAttackState();

		}

		//射撃待機時間中か判定
		if (m_shootTimer >= SHOOTING_COOLDOWN) {
			//射撃回数をリセット
			m_shootCount = 0;
		}

		return;
	}

	if (m_shootTimer < RAPID_FIRE_INTERVAL)return;
	//タイマーのリセット
	m_shootTimer = 0;
	//攻撃回数を加算
	m_shootCount++;
	//弾の発射
	m_owner.Shoot(BULLET_DATA, m_owner.GetPosition(), MyMath::ToTargetAngleRad(m_owner.GetPosition(), m_owner.GetPlayer()->GetPosition()));

}

void Boss2StateShoot::OnDraw()
{
}

void Boss2StateShoot::ResolveCollision(GameObject* other, const Collision::Result result, const GameObject::CollisionData& myData, const GameObject::CollisionData& otherData)
{

}

void Boss2StateShoot::Setup()
{
	//アニメーションの再生
	m_owner.PlayAnimation(Animation::Boss2Animation::Idle);

}

void Boss2StateShoot::Teardown()
{
	//リセット
	m_shootCount = 0;
	m_shootTimer = 0.0f;

}
