#include "Player.h"
#include"../GameObject/Character/CharacterBase.h"

namespace {

	const char* const kIdleAnimation = ".\\Resource\\Player\\Player-idle\\player-idle%d.png";

}

Player::Player()
{
}

Player::~Player()
{
}

void Player::Init()
{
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

	for (int i = 1; i < 7; i++) {

		int graph = LoadGraph(kIdleAnimation);

	}

}
