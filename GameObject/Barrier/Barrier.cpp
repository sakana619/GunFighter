#include "Barrier.h"
#include"../GameObject/GameObject.h"

#include<DxLib.h>
#include"../GameObject/Bullet/BulletBase.h"

Barrier::Barrier(Character::Type owner, float radius) :
	m_owner(owner)
{
	AddCollision(std::make_unique<Collision::Sphere>(Vector3::Zero, radius), CollisionType::Sensor);
}

void Barrier::Init()
{
}

void Barrier::Update(float deltaTime)
{
}

void Barrier::Draw()
{

	m_collisions[0].shape->DrawCollisionShape();

}

void Barrier::End()
{
}

void Barrier::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{
	//弾以外の衝突なら処理しない
	if (other->GetCollisionTag() != CollisionTag::Bullet)return;

	BulletBase* bullet = dynamic_cast<BulletBase*>(other);

	BulletData bulletData = bullet->GetData();
	//使用者と弾の使用者が同じ、または既にヒットしていれば処理しない
	if (bulletData.owner == m_owner || bullet->IsHit())return;

	//弾の衝突時処理を実行
	bullet->ExecuteOnHit();

}
