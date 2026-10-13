#include "StageSpinBullet.h"
#include"../GameObject/Bullet/BulletBase.h"

#include<DxLib.h>

StageSpinBullet::StageSpinBullet():
	m_nextWaypoint(0),
	m_waypoints()
{

	//テスト用
	Vector3 point1{ 0,0,0 };
	Vector3 point2{ 800,0,0 };
	Vector3 point3{ 800,600,0 };
	Vector3 point4{ 0,600,0 };

	m_waypoints.push_back(point1);
	m_waypoints.push_back(point2);
	m_waypoints.push_back(point3);
	m_waypoints.push_back(point4);

}

void StageSpinBullet::Update(float deltaTime)
{
	//目的地点への角度
	float targetAngleRad = MyMath::ToTargetAngleRad(m_transform.position, m_waypoints[m_nextWaypoint]);
	//移動速度の計算
	float speed = m_data.speed * deltaTime;
	//移動
	m_transform.position.x += cosf(targetAngleRad) * speed;
	m_transform.position.y += sinf(targetAngleRad) * speed;
	//目標地点との距離を計算
	float distanceSq = (m_transform.position - m_waypoints[m_nextWaypoint]).GetSqLength();
	//コリジョンの更新
	m_collisions[0].shape->SetCenterPos(m_transform.position);
	//距離の方が大きければ処理しない
	if (distanceSq > MyMath::DISTANCE_NEARY_ZERO_SQ)return;
	//次の地点に移動
	m_nextWaypoint++;
	//次の地点があれば処理しない
	if (m_nextWaypoint < m_waypoints.size() - 1)return;
	//次の地点がないので最初の地点設定する
	m_nextWaypoint = 0;

}

void StageSpinBullet::Draw()
{
	m_collisions[0].shape->DrawCollisionShape();
}

void StageSpinBullet::End()
{

}

void StageSpinBullet::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{
}
