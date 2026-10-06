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

	//ワープの画像のファイルパス
	const char* const WARP_EFFECT_FILE_PATH = ".\\Resource\\Enemy\\Effect\\Free RPG Icons Pack_Debuff_9.png";

}


Boss1StateJump::Boss1StateJump(EnemyBoss1& owner, Boss1StateMachine& stateMachine) :
	Boss1StateBase(owner, stateMachine),
	m_state(State::Aim),
	m_attackWaitTimer(0.0f),
	m_warpEffectHandle(LoadGraph(WARP_EFFECT_FILE_PATH))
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
	case Boss1StateJump::State::Aim:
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

	if (m_state == State::Attack && result.normal.y < 0 && other->GetCollisionTag() == GameObject::CollisionTag::Map) {
		//狙い状態にする
		ChangeStateAim();

	}

}

void Boss1StateJump::Setup()
{
	//狙い状態に変更
	ChangeStateAim();
	//アニメーションの再生
	m_owner.PlayAnimation(Animation::Boss1Animation::Move);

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
	if (distance.GetSqLength() < MyMath::DISTANCE_NEARY_ZERO_SQ) {
		m_state = State::Attack;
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
	//攻撃開始の座標に移動
	m_owner.SetPosition(Vector3(m_owner.GetPosition().x, ATTACK_START_HEIGHT, 0));
	//状態の変化
	m_state = State::Aim;

}
