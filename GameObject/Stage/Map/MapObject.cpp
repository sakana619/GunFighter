#include "MapObject.h"

#include<DxLib.h>

MapObject::MapObject(MapTile tile) :
	m_tile(tile),
	m_graphHandle(-1)
{
}

void MapObject::Init()
{
}

void MapObject::Draw()
{

	//DrawExtendGraph();

}

void MapObject::End()
{
}
