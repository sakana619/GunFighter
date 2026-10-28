#include "BarrierGeneratorGimmick_02.h"
#include"../GameObject/Stage/Gimmick/GimmickBase.h"

#include<DxLib.h>
#include"../GameObject/Animation/AnimationController.h"
#include"../GameObject/Bullet/BulletBase.h"

namespace {

	const char* const GRAPH_FILE_PATH = "";

	//最大HP
	constexpr int MAX_HP = 30;

}

BarrierGeneratorGimmick_02::BarrierGeneratorGimmick_02() :
	m_hp()
{
}

void BarrierGeneratorGimmick_02::Init()
{
	//コリジョンの追加
	AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, Vector3(40, 40, 0)), CollisionType::Body);

	//HPの設定
	m_hp = MAX_HP;

}

void BarrierGeneratorGimmick_02::Update(float deltaTime)
{
}

void BarrierGeneratorGimmick_02::Draw()
{
	m_collisions[0].shape->DrawCollisionShape();

	printfDx(" HP %d\n", m_hp);

}

void BarrierGeneratorGimmick_02::End()
{
}

void BarrierGeneratorGimmick_02::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{

	if (other->GetCollisionTag() != CollisionTag::Bullet)return;

	auto bullet = dynamic_cast<BulletBase*>(other);

	BulletData bulletData = bullet->GetData();
	//プレイヤーの弾以外、既にヒットしていれば処理しない
	if (bulletData.owner != Character::Type::Player || bullet->IsHit())return;

	//HPの減少
	m_hp -= bulletData.damage;
	//0以上に納める
	m_hp = MyMath::Max(m_hp, 0);

	//弾の衝突時処理を実行
	bullet->ExecuteOnHit();

}
