#include "SceneInGame.h"

#include<DxLib.h>
#include"../GameObject/Character/Player/Player.h"
#include"../Camera/Camera.h"

SceneInGame::SceneInGame() :
	m_pPlayer(nullptr),
	m_pCamera(nullptr)
{
}

void SceneInGame::Init()
{

	m_pPlayer = new Player();

	m_pPlayer->Init();

}

SceneBase* SceneInGame::Update(float deltaTime)
{
	return nullptr;
}

void SceneInGame::Draw()
{
}

void SceneInGame::End()
{
}
