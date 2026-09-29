#include "PassableFloor.h"
#include"../GameObject/Gimmick/GimmickBase.h"

#include"../GameObject/Character/CharacterBase.h"

PassableFloor::PassableFloor()
{
}

void PassableFloor::Init()
{
}

void PassableFloor::Update(float deltaTime)
{
}

void PassableFloor::Draw()
{
}

void PassableFloor::End()
{
}

void PassableFloor::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{

	if (other->GetCollisionTag() == GameObject::CollisionTag::Player) {
		CharacterBase* pHitCharacter = dynamic_cast<CharacterBase*>(other);
		HitToCharacter(pHitCharacter);
	}

}

void PassableFloor::HitToCharacter(CharacterBase* pHitCharacter)
{

	if (!pHitCharacter)return;



}
