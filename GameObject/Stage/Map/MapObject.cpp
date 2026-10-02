#include "MapObject.h"

#include<DxLib.h>
#include"../GameObject/Stage/Map/MapData.h"

MapObject::MapObject(MapTile tile) :
	m_tile(tile),
	m_graphHandle(-1)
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

	//DrawExtendGraph();

	for (auto& collision : m_collisions) {
		collision.shape->DrawCollisionShape();
	}

}

void MapObject::End()
{
}
