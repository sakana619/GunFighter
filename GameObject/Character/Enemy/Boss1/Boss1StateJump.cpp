#include "Boss1StateJump.h"
#include"../GameObject/Character/Enemy/Boss1/EnemyBoss1.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateBase.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateMachine.h"

#include"../GameObject/Bullet/BulletManager.h"
#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/GameObject.h"

namespace {

	//弾のデータ
	constexpr BulletData BULLET_DATA{
		10,		//ダメージ
		200,	//速度
		Character::Type::Enemy	//使用者
	};

	constexpr float ATTACK_WAIT_TIME = 0.3f;

}


Boss1StateJump::Boss1StateJump(EnemyBoss1& owner, Boss1StateMachine& stateMachine) :
	Boss1StateBase(owner, stateMachine),
	m_state(State::AimForPlayer),
	m_attackWaitTimer(0.0f)
{
}

void Boss1StateJump::Update(float deltaTime)
{
	//経過時間を加算
	m_elapsedTimeSec += deltaTime;

	//座標を取得
	const Vector3 playerPos = m_owner.GetPlayer()->GetPosition();
	const Vector3 ownerPos = m_owner.GetPosition();

	switch (m_state)
	{
	case Boss1StateJump::State::AimForPlayer:
		UpdateAimForPlayer(deltaTime, ownerPos, playerPos);
		break;
	case Boss1StateJump::State::Attack:
		UpdateAttack(deltaTime, ownerPos, playerPos);
		break;
	default:
		break;
	}

}

void Boss1StateJump::ResolveCollision(GameObject* other, const Collision::Result result, const GameObject::CollisionData& myData, const GameObject::CollisionData& otherData)
{
}

void Boss1StateJump::Setup()
{
}

void Boss1StateJump::Teardown()
{
	//タイマーのリセット
	m_elapsedTimeSec = 0.0f;
}

void Boss1StateJump::UpdateAimForPlayer(float deltaTime, const Vector3& ownerPos, const Vector3& playerPos)
{
	//距離を求める
	Vector3 distance = playerPos - ownerPos;
	//Y座標を考慮しない
	distance.y = 0;
	//距離の差がほぼなければ
	if (distance.GetSqLength() < 100) {
		m_state = State::Attack;
		return;
	}
	//目的の座標
	Vector3 aimPos{ playerPos.x,100,0 };
	//
	float toAimPosAngle = MyMath::ToTargetAngleRad(ownerPos, aimPos);

	float moveSpeed = 100 * deltaTime;

	float setX = ownerPos.x + cosf(toAimPosAngle) * moveSpeed;
	float setY = ownerPos.y + sinf(toAimPosAngle) * moveSpeed;

	m_owner.SetPosition(Vector3(setX, setY, 0.0f));

}

void Boss1StateJump::UpdateAttack(float deltaTime, const Vector3& ownerPos, const Vector3& playerPos)
{

	m_attackWaitTimer += deltaTime;

	if (m_attackWaitTimer < ATTACK_WAIT_TIME)return;

	float toPlayerAngle = MyMath::ToTargetAngleRad(ownerPos, playerPos);

	m_owner.GetBulletManager()->Shoot(BULLET_DATA, ownerPos, toPlayerAngle);

	m_attackWaitTimer = 0;

	m_state = State::AimForPlayer;

}
