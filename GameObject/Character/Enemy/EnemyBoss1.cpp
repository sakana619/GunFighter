#include "EnemyBoss1.h"

EnemyBoss1::EnemyBoss1()
{
}

void EnemyBoss1::Init()
{

	m_animController = std::make_unique<AnimationController>(m_graphHandle, &m_transform.position);

	AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, Vector3(100, 100, 0)), CollisionType::Body);

}

void EnemyBoss1::Update(float deltaTime)
{
}

void EnemyBoss1::Draw()
{

	for (auto& collision : m_collisions) {
		collision.shape->DrawCollisionShape();
	}

}

void EnemyBoss1::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{
}

void EnemyBoss1::Damage(int damage) 
{
	m_hp -= damage;
}
