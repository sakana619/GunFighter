#include "Boss1StateTeleportAttack.h"
#include"../GameObject/Character/Enemy/Boss1/EnemyBoss1.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateBase.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateMachine.h"

#include<DxLib.h>
#include"../GameObject/Bullet/BulletData.h"
#include"../GameObject/Character/Player/Player.h"
#include"../Utility/Vector3.h"

namespace {
	//チャージにかかる時間
	constexpr float CHARGE_COMPLETE_TIME = 1.2f;
	//行動変更までの時間
	constexpr float CHANGE_NEXTSTATE_TIME = 15.0f;

}

Boss1StateTeleportAttack::Boss1StateTeleportAttack(EnemyBoss1& owner, Boss1StateMachine& stateMachine) :
	Boss1StateBase(owner, stateMachine),
	m_state(State::Charge),
	m_teleportPos(Vector3::Zero),
	m_chargeElapsedSec(0.0f),
	m_moveEffect()
{
}

void Boss1StateTeleportAttack::Update(float deltaTime)
{

	m_elapsedTimeSec += deltaTime;

	switch (m_state)
	{
	case Boss1StateTeleportAttack::State::Charge:
		//経過時間を加算
		m_chargeElapsedSec += deltaTime;
		//行動時間になっていなければ処理しない
		if (m_chargeElapsedSec < CHARGE_COMPLETE_TIME)return;
		//行動の変更
		m_state = State::Attack;

		break;
	case Boss1StateTeleportAttack::State::Attack:

		const Vector3& ownerPos = m_owner.GetPosition();

		float toTarget = MyMath::ToTargetAngleRad(ownerPos, m_teleportPos);

		float speed = 1000 * deltaTime;

		float setX = ownerPos.x + cosf(toTarget) * speed;
		float setY = ownerPos.y + sinf(toTarget) * speed;

		//移動
		m_owner.SetPosition({ setX,setY,0.0f });

		float distanceSq = (ownerPos - m_teleportPos).GetSqLength();

		if (distanceSq < MyMath::DISTANCE_NEARY_ZERO_SQ) {
			//行動の変更
			ChangeStateCharge();
		}


		break;
	}

}

void Boss1StateTeleportAttack::OnDraw()
{
	//行き先
	DrawCircle(m_teleportPos.x, m_teleportPos.y, 5, 0x0000ff, TRUE);
}

void Boss1StateTeleportAttack::ResolveCollision(GameObject* other, const Collision::Result result, const GameObject::CollisionData& myData, const GameObject::CollisionData& otherData)
{
}

void Boss1StateTeleportAttack::Setup()
{
	ChangeStateCharge();
}

void Boss1StateTeleportAttack::Teardown()
{
	//経過時間をリセット
	m_elapsedTimeSec = 0;
}

void Boss1StateTeleportAttack::ChangeStateCharge()
{
	//行動の変更
	m_state = State::Charge;
	//瞬間移動の先の座標を設定
	m_teleportPos = m_owner.GetPlayer()->GetPosition();
	//方向の指定
	m_owner.SetDirectionFromAngle(MyMath::ToTargetAngleRad(m_owner.GetPosition(), m_teleportPos));
	//タイマーのリセット
	m_chargeElapsedSec = 0;

}
