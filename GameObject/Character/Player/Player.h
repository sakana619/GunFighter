#pragma once
#include"../GameObject/Character/CharacterBase.h"

class BulletManager;
class PlayerShoot;
class PlayerUIMenu;

class Player :public CharacterBase
{

public:

	Player(BulletManager* pBulletManager, PlayerUIMenu* pPlayerUIMenu);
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

	bool GetIsDownwardInput()const override;

	/// <summary>
	/// アクションの実行
	/// </summary>
	/// <param name="action"></param>
	void PlayAction(Animation::PlayerAction action);

	void UpdateInputMove(float deltaTime);

private:

	/// <summary>
	/// ジャンプ中か取得
	/// </summary>
	/// <returns></returns>
	bool IsJumping();

	/// <summary>
	/// アニメーションの初期化
	/// </summary>
	void InitAnimation();

	void PlayDeathEffect();

private:

	/// <summary>
	/// 射撃管理クラス
	/// </summary>
	std::unique_ptr<PlayerShoot>m_pShoot;

	/// <summary>
	/// 残り無敵時間
	/// </summary>
	float m_remainingInvincibleSec;

	/// <summary>
	/// 表示サイズ
	/// </summary>
	float m_drawScale;

	/// <summary>
	/// プレイヤーのメニュー
	/// </summary>
	PlayerUIMenu* m_pUIMenu;

};
