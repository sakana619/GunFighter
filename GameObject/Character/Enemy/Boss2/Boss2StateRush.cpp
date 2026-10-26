#include "Boss2StateRush.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateBase.h"
#include"../GameObject/Character/Enemy/Boss2/EnemyBoss2.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateMachine.h"

#include<DxLib.h>
#include<math.h>
#include"../GameObject/Bullet/BulletManager.h"
#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/GameObject.h"
#include"../Utility/MyMath.h"

namespace {
	//次のステートに変更するまでの時間
	constexpr float CHANGE_NEXTSTATE_TIME = 10.0f;

	constexpr float CHARGE_COMPLETE_TIME = 0.9f;

}

Boss2StateRush::Boss2StateRush(EnemyBoss2& owner, Boss2StateMachine& stateMachine) :
	Boss2StateBase(owner, stateMachine),
	m_isCharging(false),
	m_chargeTimerSec(0.0f),
	m_rushAngleRad(0.0f),
	m_rushDirection(Direction::Left)
{
}

void Boss2StateRush::Update(float deltaTime)
{

	//経過時間の加算
	m_elapsedTimeSec += deltaTime;

	//チャージ状態か判定
	if (m_isCharging) {

		m_chargeTimerSec += deltaTime;

		//チャージ完了していなければ処理しない
		if (m_chargeTimerSec <= CHARGE_COMPLETE_TIME) return;

		m_isCharging = false;
		//プレイヤーの方向に攻撃
		m_rushAngleRad = MyMath::ToTargetAngleRad(m_owner.GetPosition(), m_owner.GetPlayer()->GetPosition());
		//進行方向を設定
		m_rushDirection = MyMath::Abs(m_rushAngleRad) > DX_PI_F / 2 ? Direction::Left : Direction::Right;
		
	}

	Vector3 ownerPos = m_owner.GetPosition();

	float speed = 400 * deltaTime;

	ownerPos.x += cosf(m_rushAngleRad) * speed;
	ownerPos.y += sinf(m_rushAngleRad) * speed;

	m_owner.SetPosition(ownerPos);

}

void Boss2StateRush::OnDraw()
{
}

void Boss2StateRush::ResolveCollision(GameObject* other, const Collision::Result result, const GameObject::CollisionData& myData, const GameObject::CollisionData& otherData)
{

	if (myData.type != GameObject::CollisionType::Body)return;

	if (m_isCharging)return;

	//衝突方向
	auto collisionDir = ToDirectionByNormal(result.normal);
	//同じ方向への衝突なら処理しない
	if (m_rushDirection == collisionDir || Direction::Invalid == collisionDir)return;

	StartCharge();

}

void Boss2StateRush::Setup()
{

	StartCharge();

}

void Boss2StateRush::Teardown()
{
}

void Boss2StateRush::StartCharge()
{

	if (m_elapsedTimeSec >= CHANGE_NEXTSTATE_TIME) {
		m_stateMachine.ChangeRandomAttackState();
		return;
	}

	m_isCharging = true;
	m_chargeTimerSec = 0.0f;

}

Boss2StateRush::Direction Boss2StateRush::ToDirectionByNormal(const Vector3 normal)
{

	if (normal.x > 0)return Direction::Right;
	if (normal.x < 0)return Direction::Left;

	return Direction::Invalid;

}
