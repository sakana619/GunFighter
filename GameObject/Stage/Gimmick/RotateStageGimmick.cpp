#include "RotateStageGimmick.h"
#include"../GameObject/Bullet/BulletBase.h"

#include<DxLib.h>
#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/Component/Collision.h"

namespace {
	//通常時の移動速度
	constexpr float NORMAL_MOVE_SPEED = 100.0f;
	//スピードアップ時の移動速度
	constexpr float SPPED_UP_MOVE_SPEED = 800.0f;
	//スピードアップ期間
	constexpr float SPPED_UP_DURATION = 5.0f;

	//与えるダメージ量
	constexpr int DAMAGE = 10;

}

RotateStageGimmick::RotateStageGimmick() :
	m_nextWaypoint(0),
	m_waypoints(),
	m_speed(NORMAL_MOVE_SPEED),
	m_moveDirection(Vector3::Zero),
	m_state(State::Noraml),
	m_elapsedSpeedUpSec(0.0f)
{

	//テスト用
	Vector3 point1{ 50,50,0 };
	Vector3 point2{ 750,50,0 };
	Vector3 point3{ 750,550,0 };
	Vector3 point4{ 50,550,0 };

	m_waypoints.push_back(point4);
	m_waypoints.push_back(point3);
	m_waypoints.push_back(point2);
	m_waypoints.push_back(point1);

}

RotateStageGimmick::RotateStageGimmick(std::vector<Vector3> waypoints) :
	m_nextWaypoint(0),
	m_waypoints(waypoints),
	m_speed(NORMAL_MOVE_SPEED),
	m_moveDirection(Vector3::Zero),
	m_state(State::Noraml),
	m_elapsedSpeedUpSec(0.0f)
{
}

void RotateStageGimmick::Init()
{

	AddCollision(std::make_unique<Collision::Sphere>(Vector3::Zero, 30), CollisionType::Ignore);

	AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, Vector3(800, 70, 0)), CollisionType::Sensor);
	AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, Vector3(70, 600, 0)), CollisionType::Sensor);

}

void RotateStageGimmick::Update(float deltaTime)
{

	if (m_state == State::SpeedUp) {

		m_elapsedSpeedUpSec += deltaTime;

		if (m_elapsedSpeedUpSec > SPPED_UP_DURATION) {
			//パラメータの変更
			m_speed = NORMAL_MOVE_SPEED;
			m_state = State::Noraml;
		}
	}

	//目的地点への角度
	float targetAngleRad = MyMath::ToTargetAngleRad(m_transform.position, m_waypoints[m_nextWaypoint]);

	//移動方向を計算
	m_moveDirection = Vector3(cosf(targetAngleRad), sinf(targetAngleRad), 0.0f);
	//移動
	m_transform.position += m_moveDirection * m_speed * deltaTime;

	//目標地点との距離を計算
	float distanceSq = (m_transform.position - m_waypoints[m_nextWaypoint]).GetSqLength();
	//コリジョンの更新
	for (const auto& collision : m_collisions) {
		collision.shape->SetCenterPos(m_transform.position);
	}
	//距離の方が大きければ処理しない
	if (distanceSq > MyMath::DISTANCE_NEARY_ZERO_SQ)return;
	//次の地点に移動
	m_nextWaypoint++;
	//次の地点があれば処理しない
	if (m_nextWaypoint < m_waypoints.size())return;
	//次の地点がないので最初の地点設定する
	m_nextWaypoint = 0;

}

void RotateStageGimmick::Draw()
{

	for (const auto& collision : m_collisions) {
		collision.shape->DrawCollisionShape();
	}

	for (int i = 0; i < m_waypoints.size(); i++) {

		Vector3 waypoint = m_waypoints[i];

		DrawCircle(waypoint.x, waypoint.y, 7, 0x0000ff, TRUE);

	}

}

void RotateStageGimmick::End()
{

}

void RotateStageGimmick::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{
}

void RotateStageGimmick::OnHitPlayer(Player* pPlayer, const CollisionData& playerCollisionData, const CollisionData& myData)
{

	if (myData.type == CollisionType::Ignore) {
		Vector3 knockbackDirection = Vector3::Zero;
		//X軸の移動成分を計算
		float moveXAxis = cosf(MyMath::ToTargetAngleRad(m_transform.position, m_waypoints[m_nextWaypoint]));
		//進行方向にノックバックを設定する
		knockbackDirection.x = moveXAxis > 0 ? 1 : -1;

		pPlayer->Damage(DAMAGE, knockbackDirection);
	}

	else if (myData.type == CollisionType::Sensor) {
		//既にスピードアップ状態なら処理しない
		if (m_state == State::SpeedUp)return;
		//プレイヤーへの方向
		Vector3 toPlayer = pPlayer->GetPosition() - m_transform.position;
		toPlayer = toPlayer.GetNormalize();
		//内積を求める
		float dot = Vector3::Dot(toPlayer, m_moveDirection);
		//進行角度とほぼ一致していなければ処理しない
		if (dot < cosf(20 * MyMath::ToRadian))return;
		//状態の変更
		m_state = State::SpeedUp;
		//タイマーのリセット
		m_elapsedSpeedUpSec = 0;
		//速度の変更
		m_speed = SPPED_UP_MOVE_SPEED;

	}

}

void RotateStageGimmick::HitToCharacter(CharacterBase* pHitCharacter, const CollisionData& characterCollisionData, const CollisionData& myData)
{
}
