#include "Boss2StateHipDrop.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateBase.h"
#include"../GameObject/Character/Enemy/Boss2/EnemyBoss2.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateMachine.h"

#include<DxLib.h>
#include"../GameObject/Bullet/BulletData.h"
#include"../GameObject/Character/Player/Player.h"

namespace {
	//攻撃の最大回数
	constexpr int ATTACK_MAX_COUNT = 6;

	//ジャンプ時の速度
	constexpr float JUMP_SPEED = 500.0f;
	//落下時の速度
	constexpr float FALL_SPEED = 700.0f;

	//落下開始の高さ
	constexpr float FALL_START_HEIGHT = 100.0f;

	//衝撃波の攻撃データ
	constexpr BulletData SHOCKWAVE_DATA{ 
		10,		//攻撃力
		600.0f,	//速度
		1.5f,	//拡大率
		Character::Type::Enemy	//使用者
	};

}

Boss2StateHipDrop::Boss2StateHipDrop(EnemyBoss2& owner, Boss2StateMachine& stateMachine) :
	Boss2StateBase(owner, stateMachine),
	m_step(Step::Jump),
	m_attackCount(0)
{
}

void Boss2StateHipDrop::Update(float deltaTime)
{

	Vector3 ownerPos = m_owner.GetPosition();

	switch (m_step)
	{
	case Boss2StateHipDrop::Step::Jump:
	{

		float jumpAngleRad = MyMath::ToTargetAngleRad(ownerPos, m_jumpPos);

		float moveValue = JUMP_SPEED * deltaTime;

		ownerPos.x += cosf(jumpAngleRad) * moveValue;
		ownerPos.y += sinf(jumpAngleRad) * moveValue;

		m_owner.SetPosition(ownerPos);

		//移動量よりY座標の差が大きければ処理しない
		if (ownerPos.y - m_jumpPos.y > moveValue)break;

		m_step = Step::Fall;
		m_owner.PlayAnimation(Animation::Boss2Animation::Fall);

	}
		break;

	case Boss2StateHipDrop::Step::Fall:
		//下方向への移動
		ownerPos += Vector3::YAxis * FALL_SPEED * deltaTime;

		m_owner.SetPosition(ownerPos);

		break;

	}

}

void Boss2StateHipDrop::OnDraw()
{
}

void Boss2StateHipDrop::ResolveCollision(GameObject* other, const Collision::Result result, const GameObject::CollisionData& myData, const GameObject::CollisionData& otherData)
{

	if (m_step != Step::Fall || myData.type != GameObject::CollisionType::Body)return;

	//マップに着地していなければ処理しない
	if (other->GetCollisionTag() != GameObject::CollisionTag::Map && result.normal.y < 0)return;

	//ジャンプに変更
	ChangeStepJump();
	//攻撃
	GenerateShockwave();

}

void Boss2StateHipDrop::Setup()
{

	ChangeStepJump();

}

void Boss2StateHipDrop::Teardown()
{
	//リセット
	m_attackCount = 0;

}

void Boss2StateHipDrop::ChangeStepJump()
{
	//攻撃回数をチェック
	if (m_attackCount >= ATTACK_MAX_COUNT) {
		//ランダムな攻撃ステートに変更
		m_stateMachine.ChangeRandomAttackState();
	}

	//ジャンプの位置をプレイヤーのX座標に合わせる
	m_jumpPos = {
		m_owner.GetPlayer()->GetPosition().x,
		FALL_START_HEIGHT,
		0.0f
	};

	//アニメーションの再生
	m_owner.PlayAnimation(Animation::Boss2Animation::Jump);
	//画像の向きを変更
	m_owner.SetDirectionFromAngle(MyMath::ToTargetAngleRad(m_owner.GetPosition(), m_jumpPos));

	m_step = Step::Jump;

}

void Boss2StateHipDrop::GenerateShockwave()
{

	Vector3 ownerPos = m_owner.GetPosition();

	//右に攻撃
	m_owner.Shoot(SHOCKWAVE_DATA, ownerPos, 0);
	//左に攻撃
	m_owner.Shoot(SHOCKWAVE_DATA, ownerPos, -DX_PI_F);

	//攻撃回数を加算
	m_attackCount++;

}
