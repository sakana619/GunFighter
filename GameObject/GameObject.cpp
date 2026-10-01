#include "GameObject.h"
#include"../GameObject/Component/Transform.h"

#include<DxLib.h>
#include<cassert>

GameObject::GameObject():
	m_transform(),
	m_isActive(true),
	m_collisionTag(CollisionTag::Invalid)
{
}

void GameObject::Draw()
{

}

void GameObject::End()
{
}

void GameObject::DebugDraw()
{
}

void GameObject::AddCollision(std::unique_ptr<Collision::Shape> shape, CollisionType type)
{

	assert(shape && "GameObject::AddCollision : shape null");

	m_collisions.push_back({ std::move(shape),type });

}

bool GameObject::IsCharacter() const
{
	return m_collisionTag == CollisionTag::Enemy || m_collisionTag == CollisionTag::Player;
}

void GameObject::SetPosition(const Vector3& position)
{
	m_transform.position = position;
	for (auto& collision : m_collisions) {
		collision.shape->SetCenterPos(m_transform.position);
	}
}
