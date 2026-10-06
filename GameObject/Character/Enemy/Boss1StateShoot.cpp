#include "Boss1StateShoot.h"
#include"../GameObject/Character/Enemy/EnemyBoss1.h"
#include"../GameObject/Character/Enemy/Boss1StateMachine.h"

#include<DxLib.h>
#include<math.h>
#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/Bullet/BulletManager.h"
#include"../Utility/Vector3.h"

namespace {
	//次の行動までの時間
	constexpr float CHANGE_NEXTSTATE_TIME = 15.0f;
	//射撃間隔
	constexpr float SHOOT_INTERVAL_SEC = 1.0f;

	//移動速度
	constexpr float  MOVE_SPEED = 100.0f;

	//移動地点の数
	constexpr int MOVEMENT_POINT_COUNT = 7;
	//移動地点の配列
	constexpr Vector3 MOVEMENT_POINTS[MOVEMENT_POINT_COUNT]{
		Vector3(100,100,0),
		Vector3(800,600,0),
		Vector3(300,200,0),
		Vector3(700,500,0),
		Vector3(500,200,0),
		Vector3(300,500,0),
		Vector3(400,200,0)
	};
	//距離がほぼゼロの2乗
	constexpr float DISTANCE_NEARY_ZERO_SQ = 100.0f;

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

	//使用者の座標
	const Vector3& ownerPos = m_owner.GetPosition();

	//更新処理
	UpdateMove(deltaTime, ownerPos);
	UpdateShoot(deltaTime, ownerPos);

}

void Boss1StateShoot::Setup()
{
	//リセット
	m_nextMovePointIndex = GetRand(MOVEMENT_POINT_COUNT - 1);
}

void Boss1StateShoot::Teardown()
{
	//タイマーの初期化
	m_elapsedTimeSec = 0.0f;
}

void Boss1StateShoot::UpdateMove(float deltaTime, const Vector3& ownerPos)
{
	//次の地点への角度
	float toNextWayAngle = atan2f(MOVEMENT_POINTS[m_nextMovePointIndex].y - ownerPos.y, MOVEMENT_POINTS[m_nextMovePointIndex].x - ownerPos.x);
	//移動速度を計算
	float moveSpeed = MOVE_SPEED * deltaTime;
	//移動先の座標を計算
	float setPosX = ownerPos.x + cosf(toNextWayAngle) * moveSpeed;
	float setPosY = ownerPos.y + sinf(toNextWayAngle) * moveSpeed;
	//座標を設定
	m_owner.SetPosition(Vector3(setPosX, setPosY, 0.0f));

	//次の地点についていたら
	if (!IsArrivedNextPoint(ownerPos))return;

	while (true) {
		//新しく地点をランダムに決定
		int nextPoint = GetRand(MOVEMENT_POINT_COUNT - 1);
		//現在の地点とランダムで取得した地点が同じなら処理しない
		if (nextPoint == m_nextMovePointIndex)continue;
		//向かう地点の更新
		m_nextMovePointIndex = nextPoint;

		//ステート変更の時間になっているかチェック
		if (m_elapsedTimeSec > CHANGE_NEXTSTATE_TIME) {
			//ステートを変更
			//m_stateMachine.ChangeState();

		}

		break;
	}
}

void Boss1StateShoot::UpdateShoot(float deltaTime, const Vector3& ownerPos)
{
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
	//射撃
	m_owner.GetBulletManager()->Shoot(&m_owner, ownerPos, toPlayerAngle);

}

bool Boss1StateShoot::IsArrivedNextPoint(const Vector3& ownerPos)
{
	//向かう地点との距離差がほぼなければtrue
	return (ownerPos - MOVEMENT_POINTS[m_nextMovePointIndex]).GetSqLength() < DISTANCE_NEARY_ZERO_SQ;
}
