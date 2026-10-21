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

	if (m_isCharging) {

		m_chargeTimerSec += deltaTime;

		if (m_chargeTimerSec >= 0.5f) {
			//チャージ状態か判定
			m_chargeTimerSec = 0.0f;
			m_isCharging = false;
			//プレイヤーの方向に攻撃
			m_rushAngleRad = MyMath::ToTargetAngleRad(m_owner.GetPosition(), m_owner.GetPlayer()->GetPosition());

			m_rushDirection = MyMath::Abs(m_rushAngleRad) > DX_PI_F / 2 ? Direction::Left : Direction::Right;

		}

		return;

	}

	Vector3 ownerPos = m_owner.GetPosition();

	float speed = 400 * deltaTime;

	ownerPos.x += cosf(m_rushAngleRad) * speed;
	ownerPos.y += sinf(m_rushAngleRad) * speed;

	m_owner.SetPosition(ownerPos);

}

void Boss2StateRush::OnDraw()
{

	printfDx(" charge%d \n", m_isCharging);
	printfDx(" Time%f \n", m_chargeTimerSec);
	printfDx(" Angle%f \n", m_rushAngleRad);

}

void Boss2StateRush::ResolveCollision(GameObject* other, const Collision::Result result, const GameObject::CollisionData& myData, const GameObject::CollisionData& otherData)
{

	if (myData.type != GameObject::CollisionType::Body)return;

	if (m_isCharging)return;

	auto collisionDir = ToDirectionByNormal(result.normal);

	//同じ方向への衝突なら処理しない
	if (m_rushDirection == collisionDir || Direction::Invalid == collisionDir)return;

	m_isCharging = true;

}

void Boss2StateRush::Setup()
{

	m_isCharging = true;

}

void Boss2StateRush::Teardown()
{
}

Boss2StateRush::Direction Boss2StateRush::ToDirectionByNormal(const Vector3 normal)
{

	if (normal.x > 0)return Direction::Right;
	if (normal.x < 0)return Direction::Left;

	return Direction::Invalid;

}
