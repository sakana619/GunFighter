#include "Boss1StateTeleportAttack.h"
#include"../GameObject/Character/Enemy/Boss1/EnemyBoss1.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateBase.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateMachine.h"

#include<DxLib.h>
#include"../GameObject/Character/Player/Player.h"
#include"../Utility/Vector3.h"

namespace {
	//チャージにかかる時間
	constexpr float CHARGE_COMPLETE_TIME_SEC = 0.9f;
	//行動変更までの時間
	constexpr float CHANGE_NEXTSTATE_TIME_SEC = 15.0f;

	//攻撃時の移動速度
	constexpr float ATTACK_MOVE_SPEED = 1000;

	//移動エフェクトの描画角度のオフセット
	constexpr float SHOW_MOVE_EFFECT_ANGLE_OFFSET = 90 * MyMath::ToRadian;

	//移動エフェクトの描画拡大率
	constexpr float MOVE_EFFECT_DRAW_SCALE = 0.02f;

}

Boss1StateTeleportAttack::Boss1StateTeleportAttack(EnemyBoss1& owner, Boss1StateMachine& stateMachine) :
	Boss1StateBase(owner, stateMachine),
	m_state(State::Charge),
	m_teleportPos(Vector3::Zero),
	m_chargeElapsedSec(0.0f)
{


}

void Boss1StateTeleportAttack::Update(float deltaTime)
{

	m_elapsedTimeSec += deltaTime;

	switch (m_state)
	{
	case Boss1StateTeleportAttack::State::Charge:
		UpdateCharge(deltaTime);
		break;
	case Boss1StateTeleportAttack::State::Attack:
		UpdateAttack(deltaTime);
		break;
	}

	UpdateMoveEffect(deltaTime);

}

void Boss1StateTeleportAttack::OnDraw()
{

	Vector3 ownerPos = m_owner.GetPosition();
	//距離の計算
	float distance = (ownerPos - m_teleportPos).GetLength();
	//角度
	float angle = MyMath::ToTargetAngleRad(ownerPos, m_teleportPos);
	//現在地点と目標地点の中心座標
	Vector3 distanceCenter = Vector3::Lerp(ownerPos, m_teleportPos, 0.5f);
	
	DrawRotaGraph(distanceCenter.x, distanceCenter.y,
		MOVE_EFFECT_DRAW_SCALE * distance,
		angle + SHOW_MOVE_EFFECT_ANGLE_OFFSET,
		m_moveEffect[m_effectMotionFrame], TRUE);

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
}

void Boss1StateTeleportAttack::UpdateCharge(float deltaTime)
{
	//経過時間を加算
	m_chargeElapsedSec += deltaTime;
	//行動時間になっていなければ処理しない
	if (m_chargeElapsedSec < CHARGE_COMPLETE_TIME_SEC)return;
	//行動の変更
	m_state = State::Attack;

}

void Boss1StateTeleportAttack::UpdateAttack(float deltaTime)
{

	const Vector3& ownerPos = m_owner.GetPosition();
	//目標への角度
	float toTarget = MyMath::ToTargetAngleRad(ownerPos, m_teleportPos);
	//速度の計算
	float speed = ATTACK_MOVE_SPEED * deltaTime;
	//移動先の座標を計算
	float setX = ownerPos.x + cosf(toTarget) * speed;
	float setY = ownerPos.y + sinf(toTarget) * speed;
	//移動
	m_owner.SetPosition({ setX,setY,0.0f });

	//目標地点との距離を計算
	float distanceSq = (ownerPos - m_teleportPos).GetSqLength();
	//距離の差があるなら処理しない
	if (distanceSq > MyMath::DISTANCE_NEARY_ZERO_SQ) return;
	//ステート変更時間ならtrue
	bool isChangeTime = m_elapsedTimeSec >= CHANGE_NEXTSTATE_TIME_SEC;

	if (isChangeTime) {
		//ランダムにステートの変更
		m_stateMachine.ChangeRandomAttackState();
	}
	else {
		//行動の変更
		ChangeStateCharge();
	}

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
