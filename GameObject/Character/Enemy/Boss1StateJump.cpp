#include "Boss1StateJump.h"
#include"../GameObject/Character/Enemy/EnemyBoss1.h"
#include"../GameObject/Character/Enemy/Boss1StateBase.h"
#include"../GameObject/Character/Enemy/Boss1StateMachine.h"

#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/GameObject.h"

Boss1StateJump::Boss1StateJump(EnemyBoss1& owner, Boss1StateMachine& stateMachine) :
	Boss1StateBase(owner, stateMachine),
	m_state(State::AimForPlayer)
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
	auto otherTag = other->GetCollisionTag();

	//プレイヤーに当たっていたら
	if (otherTag == GameObject::CollisionTag::Player) {
		//other->Damage();
	}

	//マップに当たっていたら
	if (otherTag == GameObject::CollisionTag::Map) {

	}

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

	float toPlayerAngle = MyMath::ToTargetAngleRad(ownerPos, playerPos);

	float moveSpeed = 200 * deltaTime;

	float setX = ownerPos.x + cosf(toPlayerAngle) * moveSpeed;
	float setY = ownerPos.y + sinf(toPlayerAngle) * moveSpeed;

	m_owner.SetPosition(Vector3(setX, setY, 0.0f));

}
