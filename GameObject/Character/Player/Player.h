#pragma once
#include"../GameObject/Character/CharacterBase.h"

class BulletManager;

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

	Character::Type GetType()const override { return Character::Type::Player; }

	bool GetIsDownwradInput()const override;

private:


	void UpdateInputMove(float deltaTime);


private:

	enum class Action {
		Idle,
		Run,
		Jump,
		Shoot,
		Dead,

		MAX,
	};

	/// <summary>
	/// アクションの実行
	/// </summary>
	/// <param name="action"></param>
	void PlayAction(Action action);

	void InitAnimation();

private:

	Action m_state;

	BulletManager* m_pBulletManager;

	float m_shootTimerSec;

	Vector3 m_targetPoint;

};
