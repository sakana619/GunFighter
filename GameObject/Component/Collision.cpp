#include "Collision.h"
#include"../Utility/Vector3.h"

#include<DxLib.h>
#include"CollisionJudge.h"
#include"../../Utility/MyMath.h"

Collision::Result Collision::Shape::CheckCollision(const Shape& other) const
{
	return CollisionJudge::CheckCollision(*this, other);
}

void Collision::AABB::DrawCollisionShape(int color)
{
	if (!m_isActive)return;

	//自分の端の座標
	Vector3 minPos = m_centerPos - m_halfSize;
	Vector3 maxPos = m_centerPos + m_halfSize;

	DrawBox(minPos.x, maxPos.y, maxPos.x, minPos.y, color, FALSE);

}

void Collision::Sphere::DrawCollisionShape(int color)
{
	if (!m_isActive)return;
	DrawCircle(m_centerPos.x, m_centerPos.y, m_radius, color, FALSE);
}
