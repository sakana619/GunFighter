#include "RotateStateGimmick.h"
#include"../GameObject/Bullet/BulletBase.h"

#include<DxLib.h>
#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/Component/Collision.h"

RotateStateGimmick::RotateStateGimmick() :
	m_nextWaypoint(0),
	m_waypoints(),
	m_speed(800)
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

RotateStateGimmick::RotateStateGimmick(std::vector<Vector3> waypoints) :
	m_nextWaypoint(0),
	m_waypoints(waypoints),
	m_speed(0)
{
}

void RotateStateGimmick::Init()
{

	AddCollision(std::make_unique<Collision::Sphere>(Vector3::Zero, 30), CollisionType::Ignore);

	AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, Vector3(400, 70, 0)), CollisionType::Sensor);

}

void RotateStateGimmick::Update(float deltaTime)
{
	//目的地点への角度
	float targetAngleRad = MyMath::ToTargetAngleRad(m_transform.position, m_waypoints[m_nextWaypoint]);
	//移動速度の計算
	float moveSpeed = m_speed * deltaTime;
	//移動
	m_transform.position.x += cosf(targetAngleRad) * moveSpeed;
	m_transform.position.y += sinf(targetAngleRad) * moveSpeed;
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

void RotateStateGimmick::Draw()
{

	for (const auto& collision : m_collisions) {
		collision.shape->DrawCollisionShape();
	}

	for (int i = 0; i < m_waypoints.size(); i++) {

		Vector3 waypoint = m_waypoints[i];

		DrawCircle(waypoint.x, waypoint.y, 7, 0x0000ff, TRUE);

	}

}

void RotateStateGimmick::End()
{

}

void RotateStateGimmick::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{
}

void RotateStateGimmick::OnHitPlayer(Player* pPlayer, const CollisionData& playerCollisionData, const CollisionData& myData)
{

	if (myData.type == CollisionType::Sensor)return;

	Vector3 knockbackDirection = Vector3::Zero;
	//X軸の移動成分を計算
	float moveXAxis = cosf(MyMath::ToTargetAngleRad(m_transform.position, m_waypoints[m_nextWaypoint]));
	//進行方向にノックバックを設定する
	knockbackDirection.x = moveXAxis > 0 ? 1 : -1;

	pPlayer->Damage(10, knockbackDirection);

}

void RotateStateGimmick::HitToCharacter(CharacterBase* pHitCharacter, const CollisionData& characterCollisionData, const CollisionData& myData)
{
}
