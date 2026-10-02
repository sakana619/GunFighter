#include "BulletResourceManager.h"

#include<DxLib.h>
#include<string>
#include<cassert>
#include"../GameObject/Bullet/BulletBase.h"

namespace {
	//通常のプレイヤーの弾
	const char* const PLAYER_BULLET_PATH = ".\\Resource\\Bullet\\Player-Shoot\\player-shoot";
	constexpr int PLAYER_BULLET_ANIM_COUNT = 4;
	//ヒット時のプレイヤーの弾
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
	//状態のID
	int stateNormalID = static_cast<int>(Animation::BulletAnimation::Normal);
	int stateHitID = static_cast<int>(Animation::BulletAnimation::Hit);

	//--------------------------------------------------------------
	// プレイヤーの弾の読み込み
	//--------------------------------------------------------------

	//プレイヤーの画像ID
	int playerID = static_cast<int>(Character::Type::Player);

	//プレイヤーの弾の画像リスト
	BulletGraph playerGraphList;

	//サイズの変更
	playerGraphList.resize(static_cast<int>(Animation::BulletAnimation::Max));
	playerGraphList[stateNormalID].reserve(PLAYER_BULLET_ANIM_COUNT);

	for (int i = 0; i < PLAYER_BULLET_ANIM_COUNT; i++) {
		//ファイルパスの作成
		std::string filePath = PLAYER_BULLET_PATH + std::to_string(i + 1) + ".png";
		//画像の読み込み
		int graphHandle = LoadGraph(filePath.c_str());
		//読み込みに失敗していたら警告
		assert(graphHandle != -1 && "プレイヤーの弾読み込み失敗");
		//画像の追加
		playerGraphList[stateNormalID].push_back(graphHandle);

	}

	for (int i = 0; i < PLAYER_HIT_BULLET_ANIM_COUNT; i++) {
		//ファイルパスの作成
		std::string filePath = PLAYER_HIT_BULLET_PATH + std::to_string(i + 1) + ".png";
		//画像の読み込み
		int graphHandle = LoadGraph(filePath.c_str());
		//読み込みに失敗していたら警告
		assert(graphHandle != -1 && "プレイヤーの弾読み込み失敗");
		//画像の追加
		playerGraphList[stateHitID].push_back(graphHandle);

	}
	//プレイヤーの弾の画像をセットする
	m_graphList[playerID] = playerGraphList;

	m_graphList[1] = playerGraphList;

}

void BulletResourceManager::DeleteGraphHandle()
{

	for (auto& characterBulletGraph : m_graphList) {
		for (int stateNumber = 0; stateNumber < characterBulletGraph.size(); stateNumber++) {
			for (int animNumber = 0; animNumber < characterBulletGraph[stateNumber].size(); animNumber++) {

				DeleteGraph(characterBulletGraph[stateNumber][animNumber]);

			}
		}
	}

}
