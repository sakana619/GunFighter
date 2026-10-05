#pragma once
#include"../GameObject/Character/CharacterBase.h"

class BulletManager;
class PlayerShoot;

class Player :public CharacterBase
{

public:

	Player(BulletManager* pBullletManager);
	~Player()override;

	void Init()override;
	void Update(float deltaTime)override;
	void Draw()override;
	void End()override;

	/// <summary>
	/// 衝突結果の解決を行う
	/// </summary>
	/// <param name="result"></param>
	/// <param name="myData"></param>
	/// <param name="otherData"></param>
	/// <param name="other"></param>
	void ResolveCollision(
		GameObject* other,
		const Collision::Result result,
		const CollisionData& myData,
		const CollisionData& otherData)override;

	void Damage(int damage)override;

	Character::Type GetCharacterType()const override { return Character::Type::Player; }

	bool GetIsDownwradInput()const override;

	/// <summary>
	/// アクションの実行
	/// </summary>
	/// <param name="action"></param>
	void PlayAction(Animation::PlayerAction action);

	void UpdateInputMove(float deltaTime);

private:


	void InitAnimation();

private:

	Animation::PlayerAction m_state;

	std::unique_ptr<PlayerShoot>m_pShoot;

	float m_remainingInvincibleSec;

};
