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

	m_pPlayer->Update(deltaTime);

	printfDx(" deltaTime %f\n",deltaTime);

	return nullptr;
}

void SceneInGame::Draw()
{

	m_pPlayer->Draw();

}

void SceneInGame::End()
{
}
