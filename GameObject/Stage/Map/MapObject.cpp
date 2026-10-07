#include "MapObject.h"

#include<DxLib.h>
#include"../GameObject/Stage/Map/MapData.h"

namespace {

	constexpr float HALF_SIZE = MapData::MAP_OBJECT_SIZE / 2;

}

MapObject::MapObject(MapTile tile, int graphHandle):
	m_tile(tile),
	m_graphHandle(graphHandle)
{
}

void MapObject::Init()
{

	//タイルがあるならコリジョンの追加
	if (m_tile != MapTile::None) {
		Vector3 collisionSize = Vector3(MapData::MAP_OBJECT_SIZE, MapData::MAP_OBJECT_SIZE, 0.0f);
		AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, collisionSize), CollisionType::Body);
	}

	m_collisionTag = CollisionTag::Map;

}

void MapObject::Draw()
{

	DrawExtendGraph(m_transform.position.x - HALF_SIZE, m_transform.position.y - HALF_SIZE, m_transform.position.x + HALF_SIZE, m_transform.position.y + HALF_SIZE, m_graphHandle, TRUE);

	for (auto& collision : m_collisions) {
		collision.shape->DrawCollisionShape();
	}

}

void MapObject::End()
{
}
