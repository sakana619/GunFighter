#include "GimmickBase.h"
#include"../GameObject/GameObject.h"

#include"../GameObject/Animation/AnimationController.h"

GimmickBase::GimmickBase() :
	m_graphHandle(),
	m_animController(nullptr)
{
	m_collisionTag = CollisionTag::Gimmick;
}
