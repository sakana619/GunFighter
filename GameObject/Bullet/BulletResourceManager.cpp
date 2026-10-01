#include "BulletResourceManager.h"

#include<DxLib.h>
#include<string>
#include<cassert>
#include"../GameObject/Bullet/BulletBase.h"

namespace {

	const char* const PLAYER_BULLET_PATH = ".\\Resource\\Bullet\\Player-Shoot\\player-shoot";
	constexpr int PLAYER_BULLET_ANIM_COUNT = 4;

	const char* const PLAYER_HIT_BULLET_PATH = ".\\Resource\\Bullet\\Player-shoot-hit\\player-shoot-hit";
	constexpr int PLAYER_HIT_BULLET_ANIM_COUNT = 4;

}

BulletResourceManager::BulletResourceManager()
{
}

BulletResourceManager& BulletResourceManager::GetInstance()
{
	static BulletResourceManager instance;
	return instance;
}

std::vector<std::vector<int>> BulletResourceManager::GetGraphHandle(Character::Type type)
{
	return m_graphList[static_cast<int>(type)];
}

void BulletResourceManager::LoadGraphHandle()
{

	int stateNormalID = static_cast<int>(BulletBase::State::Normal);
	int stateHitID = static_cast<int>(BulletBase::State::Hit);

	//--------------------------------------------------------------
	// プレイヤーの弾の読み込み
	//--------------------------------------------------------------

	int playerID = static_cast<int>(Character::Type::Player);

	//プレイヤーの弾の画像リスト
	BulletGraph playerGraphList;

	//サイズの変更
	playerGraphList.resize(static_cast<int>(BulletBase::State::Max));
	playerGraphList[stateNormalID].reserve(PLAYER_BULLET_ANIM_COUNT);

	for (int i = 0; i < PLAYER_BULLET_ANIM_COUNT; i++) {

		std::string filePath = PLAYER_BULLET_PATH + std::to_string(i + 1) + ".png";

		int graphHandle = LoadGraph(filePath.c_str());

		assert(graphHandle != -1 && "プレイヤーの弾読み込み失敗");

		playerGraphList[stateNormalID].push_back(graphHandle);

	}

	for (int i = 0; i < PLAYER_HIT_BULLET_ANIM_COUNT; i++) {

		std::string filePath = PLAYER_HIT_BULLET_PATH + std::to_string(i + 1) + ".png";

		int graphHandle = LoadGraph(filePath.c_str());

		assert(graphHandle != -1 && "プレイヤーの弾読み込み失敗");

		playerGraphList[stateHitID].push_back(graphHandle);

	}

	m_graphList[playerID] = (playerGraphList);

}

void BulletResourceManager::DeleteGraphHandle()
{

	for (auto& bulletGraph : m_graphList) {

		for (int characterID = 0; characterID < bulletGraph.size(); characterID++) {

			for (int animNumber = 0; animNumber < bulletGraph[characterID].size(); animNumber++) {

				DeleteGraph(bulletGraph[characterID][animNumber]);

			}

		}

	}

}
