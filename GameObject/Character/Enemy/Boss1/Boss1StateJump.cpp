#include "Boss1StateJump.h"
#include"../GameObject/Character/Enemy/Boss1/EnemyBoss1.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateBase.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateMachine.h"

#include<DxLib.h>
#include"../GameObject/Bullet/BulletManager.h"
#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/GameObject.h"

namespace {

	//狙い状態の移動速度
	constexpr float AIM_MOVE_SPEED = 150.0f;

	//攻撃の待機時間
	constexpr float ATTACK_WAIT_TIME = 0.3f;
	//攻撃のスタート開始の高さ
	constexpr float ATTACK_START_HEIGHT = 100.0f;
	//攻撃の方向
	constexpr Vector3 ATTACK_MOVE_DIRECTION{ 0.0f,1.0f,0.0f };
	//攻撃の移動速度
	constexpr float ATTACK_MOVE_SPEED = 500.0f;
	//攻撃回数
	constexpr int ATTACK_COUNT = 4;

}


Boss1StateJump::Boss1StateJump(EnemyBoss1& owner, Boss1StateMachine& stateMachine) :
	Boss1StateBase(owner, stateMachine),
	m_state(State::Aim),
	m_attackWaitTimer(0.0f),
	m_attackedCount(0)
{

	m_owner.AddCollision(std::make_unique<Collision::Sphere>(Vector3::Zero, 30), GameObject::CollisionType::Sensor);

	const auto& collisionData = m_owner.GetCollisionData();

	for (int i = 0; i < collisionData.size(); i++) {

		const auto& collision = collisionData[i];

		if (collision.type != GameObject::CollisionType::Sensor)continue;

		m_pAscentSearchCollision = collision.shape.get();

		break;

	}

}

void Boss1StateJump::Update(float deltaTime)
{
	//経過時間を加算
	m_elapsedTimeSec += deltaTime;

	//座標を取得
	const Vector3 playerPos = m_owner.GetPlayer()->GetPosition();
	const Vector3& ownerPos = m_owner.GetPosition();

	switch (m_state)
	{
	case Boss1StateJump::State::Aim:
		UpdateAimForPlayer(deltaTime, ownerPos, playerPos);
		break;
	case Boss1StateJump::State::Attack:
		UpdateAttack(deltaTime, ownerPos, playerPos);
		break;
	case Boss1StateJump::State::SearchAscent:
	{

		const Vector3& collisionPos = m_pAscentSearchCollision->GetCenterPos();

		//スピード
		float moveSpeed = 600 * deltaTime;
		//設定する座標を計算
		float setX = collisionPos.x + cosf(m_ascentAngleRad) * moveSpeed;
		float setY = collisionPos.y + sinf(m_ascentAngleRad) * moveSpeed;
		//座標の設定
		m_pAscentSearchCollision->SetCenterPos(Vector3(setX, setY, 0.0f));

		printfDx(" colPos.x %f\n", collisionPos.x);
		printfDx(" colPos.y %f\n", collisionPos.y);


	}
		break;

	case Boss1StateJump::State::Ascent:
	{

		//スピード
		float moveSpeed = 1200 * deltaTime;
		//設定する座標を計算
		float setX = ownerPos.x + cosf(m_ascentAngleRad) * moveSpeed;
		float setY = ownerPos.y + sinf(m_ascentAngleRad) * moveSpeed;
		//座標の設定
		m_owner.SetPosition(Vector3(setX, setY, 0.0f));

		if (ownerPos.y - ATTACK_START_HEIGHT < MyMath::Epsilon) {
			ChangeStateAim();
		}
		else if ((ownerPos - m_ascentPos).GetSqLength() < MyMath::DISTANCE_NEARY_ZERO_SQ) {
			m_ascentAngleRad = DX_PI_F - m_ascentAngleRad;

			m_state = State::SearchAscent;
		}

	}
		break;

	default:
		break;
	}

	printfDx(" ascentAngle %f\n", m_ascentAngleRad);
	printfDx(" state %d\n", static_cast<int>(m_state));

	UpdateMoveEffect(deltaTime);

}

void Boss1StateJump::OnDraw()
{

	for (int i = 0; i < m_owner.GetCollisionData().size(); i++) {

		m_owner.GetCollisionData()[i].shape->DrawCollisionShape();

	}

	if (m_state != State::SearchAscent && m_state != State::Ascent)return;

	Vector3 ownerPos = m_owner.GetPosition();
	//距離の計算
	float distance = (ownerPos - m_ascentPos).GetLength();
	//角度
	float angle = MyMath::ToTargetAngleRad(ownerPos, m_ascentPos);
	//現在地点と目標地点の中心座標
	Vector3 distanceCenter = Vector3::Lerp(ownerPos, m_ascentPos, 0.5f);

	DrawRotaGraph(distanceCenter.x, distanceCenter.y,
		0.02f * distance,
		angle + 90 * MyMath::ToRadian,
		m_moveEffect[m_effectMotionFrame], TRUE);

}

void Boss1StateJump::ResolveCollision(GameObject* other, const Collision::Result result, const GameObject::CollisionData& myData, const GameObject::CollisionData& otherData)
{

	if (other->GetCollisionTag() != GameObject::CollisionTag::Map)return;

	//衝突したのが本体なら
	if (myData.type == GameObject::CollisionType::Body) {
		//押し戻し量の計算
		Vector3 push = result.normal * result.penetration;
		//攻撃状態で、Y軸の当たり判定なら
		if (m_state == State::Attack && result.normal.y < 0) {

			m_owner.SetPosition(m_owner.GetPosition() + push);

			m_ascentAngleRad = -20 * MyMath::ToRadian;

			m_state = State::SearchAscent;

		}

		if (m_state == State::Ascent && MyMath::Abs(result.normal.x) > 0) {

			m_owner.SetPosition(m_owner.GetPosition() + push);

			m_ascentAngleRad = DX_PI_F - m_ascentAngleRad;

		}
	}
	//衝突したのがセンサーなら
	else if (myData.type == GameObject::CollisionType::Sensor) {
		//X軸の衝突なら
		if (m_state == State::SearchAscent && MyMath::Abs(result.normal.x) > 0) {

			m_state = State::Ascent;

			m_ascentPos = m_pAscentSearchCollision->GetCenterPos();

		}
	}

}

void Boss1StateJump::Setup()
{
	//狙い状態に変更
	ChangeStateAim();
	//アニメーションの再生
	m_owner.PlayAnimation(Animation::Boss1Animation::Move);

	m_pAscentSearchCollision->SetActive(true);

}

void Boss1StateJump::Teardown()
{
	m_attackedCount = 0;

	m_pAscentSearchCollision->SetActive(false);

}

void Boss1StateJump::UpdateAimForPlayer(float deltaTime, const Vector3& ownerPos, const Vector3& playerPos)
{
	//距離を求める
	Vector3 distance = playerPos - ownerPos;
	//Y座標を考慮しない
	distance.y = 0;
	//距離の差がほぼなければ
	if (distance.GetSqLength() < MyMath::DISTANCE_NEARY_ZERO_SQ) {
		//状態の変化
		m_state = State::Attack;
		//攻撃回数を加算
		m_attackedCount++;

		m_attackWaitTimer = 0.0f;

		return;
	}
	//目的の座標
	Vector3 aimPos{ playerPos.x,ATTACK_START_HEIGHT,0 };
	//目的の座標へのアングル
	float toAimPosAngle = MyMath::ToTargetAngleRad(ownerPos, aimPos);
	//スピード
	float moveSpeed = AIM_MOVE_SPEED * deltaTime;
	//設定する座標を計算
	float setX = ownerPos.x + cosf(toAimPosAngle) * moveSpeed;
	float setY = ownerPos.y + sinf(toAimPosAngle) * moveSpeed;
	//座標の設定
	m_owner.SetPosition(Vector3(setX, setY, 0.0f));

}

void Boss1StateJump::UpdateAttack(float deltaTime, const Vector3& ownerPos, const Vector3& playerPos)
{
	//タイマーの加算
	m_attackWaitTimer += deltaTime;
	//攻撃の待機時間なら処理しない
	if (m_attackWaitTimer < ATTACK_WAIT_TIME)return;

	//移動
	m_owner.SetPosition(ownerPos + ATTACK_MOVE_DIRECTION * ATTACK_MOVE_SPEED * deltaTime);

}

void Boss1StateJump::ChangeStateAim()
{
	//攻撃した回数が攻撃回数より多くなったら
	if (m_attackedCount > ATTACK_COUNT) {
		m_stateMachine.ChangeRandomAttackState();
	}

	//状態の変化
	m_state = State::Aim;

}
