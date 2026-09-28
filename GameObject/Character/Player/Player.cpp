#include "Player.h"
#include"../GameObject/Character/CharacterBase.h"

#include<DxLib.h>
#include<string>
#include<cassert>

namespace {

	const char* const IDLE_ANIMATION_PATH = ".\\Resource\\Player\\Player-idle\\player-idle";

}

Player::Player()
{
}

Player::~Player()
{
}

void Player::Init()
{

	InitAnimation();

}

void Player::Update(float deltaTime)
{
}

void Player::Draw()
{

	m_animController->Draw(1, m_direction);

}

void Player::End()
{
}

void Player::ResolveCollision(const Collision::Result result, const CollisionData& myData, const CollisionData& otherData, CollisionTag other)
{
}

void Player::PlayAction(Action action)
{

	m_state = action;
	//m_animController->PlayAnimation();

}

void Player::InitAnimation()
{

	int animCount = static_cast<int>(Animation::PlayerAnimation::Max);
	//
	m_animData.resize(animCount);
	//
	m_graphHandle.resize(animCount);

	//待機アニメーションの番号
	int idleAnimID = static_cast<int>(Action::Idle);
	//待機アニメーションの総フレーム数
	int idleAnimFrameCount = 7;
	//要素の確保
	m_graphHandle[idleAnimID].reserve(idleAnimFrameCount);

	for (int i = 0; i < idleAnimFrameCount; i++) {
		//ファイルパスの作成
		std::string filePath = IDLE_ANIMATION_PATH + std::to_string(i + 1) + ".png";
		//画像の読み込み
		int graph = LoadGraph(filePath.c_str());
		//失敗していたら警告
		assert(graph != -1 && "プレイヤーの待機アニメーション読み込み失敗");
		//画像の追加
		m_graphHandle[idleAnimID].push_back(graph);

	}


	m_animController = std::make_unique<AnimationController>(m_graphHandle);

}
