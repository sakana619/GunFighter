#include "Boss1StateShoot.h"

#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/Bullet/BulletManager.h"
#include"../GameObject/Character/Enemy/EnemyBoss1.h"
#include"../Utility/Vector3.h"

namespace {
	//射撃間隔
	constexpr float SHOOT_INTERVAL_SEC = 1.0f;
	//移動地点の配列
	constexpr Vector3 MOVEMENT_POINTS[]{
		Vector3(100,100,0),
		Vector3(800,600,0),
		Vector3(300,200,0),
		Vector3(700,500,0),
		Vector3(500,200,0),
		Vector3(300,500,0),
		Vector3(400,200,0)
	};

}

Boss1StateShoot::Boss1StateShoot(EnemyBoss1& owner, Boss1StateMachine& stateMachine) :
	Boss1StateBase(owner, stateMachine),
	m_IntervalTimerSec(0.0f),
	m_nextMovePointIndex(0)
{
}

void Boss1StateShoot::Update(float deltaTime)
{

	//経過時間の加算
	m_elapsedTimeSec += deltaTime;

	const Vector3& ownerPos = m_owner.GetPosition();

	if ((ownerPos - MOVEMENT_POINTS[m_nextMovePointIndex]).GetSqLength() < 100) {
		m_nextMovePointIndex++;
	}

	float toNextWayAngle = atan2f(MOVEMENT_POINTS[m_nextMovePointIndex].y - ownerPos.y, MOVEMENT_POINTS[m_nextMovePointIndex].x - ownerPos.x);

	float moveSpeed = 100 * deltaTime;

	float setPosX = ownerPos.x + cosf(toNextWayAngle) * moveSpeed;
	float setPosY = ownerPos.y + sinf(toNextWayAngle) * moveSpeed;

	m_owner.SetPosition(Vector3(setPosX, setPosY, 0.0f));

	//射撃タイマーの加算
	m_IntervalTimerSec += deltaTime;
	//射撃可能か判定
	if (m_IntervalTimerSec < SHOOT_INTERVAL_SEC)return;
	//タイマーのリセット
	m_IntervalTimerSec = 0.0f;

	//座標を取得
	const Vector3& playerPos = m_owner.GetPlayer()->GetPosition();
	//プレイヤーの方向を計算
	float toPlayerAngle = atan2f(playerPos.y - ownerPos.y, playerPos.x - ownerPos.x);

	m_owner.GetBulletManager()->Shoot(&m_owner, ownerPos, toPlayerAngle);

}

void Boss1StateShoot::Load()
{
	m_nextMovePointIndex = 0;
}

void Boss1StateShoot::Clear()
{
}
