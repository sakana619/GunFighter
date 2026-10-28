#include "BarrierGeneratorGimmick_02.h"
#include"../GameObject/Stage/Gimmick/GimmickBase.h"

#include<DxLib.h>
#include"../GameObject/Animation/AnimationController.h"

namespace {

	const char* const GRAPH_FILE_PATH = "";

	//ç≈ëÂHP
	constexpr int MAX_HP = 30;

}

BarrierGeneratorGimmick_02::BarrierGeneratorGimmick_02() :
	m_hp()
{
}

void BarrierGeneratorGimmick_02::Init()
{

	AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, Vector3(40, 40, 0)), CollisionType::Body);

}

void BarrierGeneratorGimmick_02::Update(float deltaTime)
{
}

void BarrierGeneratorGimmick_02::Draw()
{
	m_collisions[0].shape->DrawCollisionShape();
}

void BarrierGeneratorGimmick_02::End()
{
}

void BarrierGeneratorGimmick_02::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{
}
