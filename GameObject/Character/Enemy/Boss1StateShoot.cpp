#include "Boss1StateShoot.h"

#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/Bullet/BulletManager.h"
#include"../GameObject/Character/Enemy/EnemyBoss1.h"
#include"../Utility/Vector3.h"

namespace {

	constexpr float SHOOT_INTERVAL_SEC = 0.2f;

}

Boss1StateShoot::Boss1StateShoot(EnemyBoss1& owner, Boss1StateMachine& stateMachine) :
	Boss1StateBase(owner, stateMachine),
	m_IntervalTimerSec(0.0f)
{
}

void Boss1StateShoot::Update(float deltaTime)
{
	//タイマーの加算
	m_IntervalTimerSec += deltaTime;
	//射撃可能か判定
	if (m_IntervalTimerSec < SHOOT_INTERVAL_SEC)return;
	//タイマーのリセット
	m_IntervalTimerSec = 0.0f;

	//座標を取得
	const Vector3& playerPos = m_owner.GetPlayer()->GetPosition();
	const Vector3& ownerPos = m_owner.GetPosition();
	//プレイヤーの方向を計算
	float toPlayerAngle = atan2f(playerPos.y - ownerPos.y, playerPos.x - ownerPos.x);

	m_owner.GetBulletManager()->Shoot(&m_owner, ownerPos, toPlayerAngle);

	float setPosX = ownerPos.x + cosf(toPlayerAngle) * 200 * deltaTime;
	float setPosY = ownerPos.y + sinf(toPlayerAngle) * 200 * deltaTime;

	m_owner.SetPosition(Vector3(setPosX, setPosY, 0.0f));

}

void Boss1StateShoot::Load()
{
}

void Boss1StateShoot::Clear()
{
}
