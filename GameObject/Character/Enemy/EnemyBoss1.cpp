#include "EnemyBoss1.h"

#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/Bullet/BulletManager.h"
#include"../GameObject/Character/Enemy/Boss1StateMachine.h"

EnemyBoss1::EnemyBoss1(Player* pPlayer, BulletManager* pBulletMgr) :
	EnemyBase(pPlayer, pBulletMgr),
	m_stateMachine(nullptr)
{
}

void EnemyBoss1::Init()
{

	m_animController = std::make_unique<AnimationController>(m_graphHandle, &m_transform.position);


	m_stateMachine = std::make_unique<Boss1StateMachine>(*this);
	//初期化
	m_stateMachine->Init();
	//ステートの設定
	m_stateMachine->ChangeState(Animation::Boss1Action::Shoot);

	AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, Vector3(100, 100, 0)), CollisionType::Body);

}

void EnemyBoss1::Update(float deltaTime)
{

	const Vector3& playerPos = m_pPlayer->GetPosition();

	float toPlayer = atan2f(playerPos.y - m_transform.position.y, playerPos.x - m_transform.position.x);

	m_pBulletMgr->Shoot(this, toPlayer);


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
