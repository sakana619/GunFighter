#include "StageSpinBullet.h"
#include"../GameObject/Bullet/BulletBase.h"

#include<DxLib.h>

StageSpinBullet::StageSpinBullet():
	m_nextWaypoint(0),
	m_waypoints()
{

	Vector3 point1{ 0,0,0 };
	Vector3 point2{ 800,0,0 };
	Vector3 point3{ 800,600,0 };
	Vector3 point4{ 0,600,0 };

	m_waypoints.push_back(point1);
	m_waypoints.push_back(point2);
	m_waypoints.push_back(point3);
	m_waypoints.push_back(point4);

}

void StageSpinBullet::Init()
{
	AddCollision(std::make_unique<Collision::Sphere>(Vector3::Zero, 90), CollisionType::Body);
}

void StageSpinBullet::Update(float deltaTime)
{

	float distanceSq = (m_transform.position - m_waypoints[m_nextWaypoint]).GetSqLength();

	if (distanceSq < MyMath::DISTANCE_NEARY_ZERO_SQ)return;

	m_nextWaypoint++;

	if (m_nextWaypoint < m_waypoints.size() - 1)return;

	m_nextWaypoint = 0;

}

void StageSpinBullet::Draw()
{

}

void StageSpinBullet::End()
{

}

void StageSpinBullet::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{
}
