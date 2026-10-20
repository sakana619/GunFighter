#pragma once
#include"../GameObject/Character/CharacterBase.h"

class BulletManager;
class PlayerShoot;
class GameMainMenu;

class Player :public CharacterBase
{

public:

	Player(BulletManager* pBulletManager, GameMainMenu* pPlayerUIMenu);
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

	void Damage(int damage, Vector3 knockDirection = Vector3::Zero)override;

	Character::Type GetCharacterType()const override { return Character::Type::Player; }

	bool GetIsDownwardInput()const override;

	/// <summary>
	/// アクションの実行
	/// </summary>
	/// <param name="action"></param>
	void PlayAction(Animation::PlayerAction action);

	/// <summary>
	/// 死亡処理が終了したか取得
	/// シーン遷移で使う
	/// </summary>
	/// <returns></returns>
	bool IsFinishedDeathAction();

private:

	void UpdateResolveKnockback(float deltaTime);

	void UpdateInputMove(float deltaTime);

	/// <summary>
	/// ジャンプ中か取得
	/// </summary>
	/// <returns></returns>
	bool IsJumping();

	/// <summary>
	/// 射撃中か取得
	/// </summary>
	/// <returns></returns>
	bool IsShooting();

	/// <summary>
	/// アニメーションの初期化
	/// </summary>
	void InitAnimation();

	void PlayDeathAction();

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
	/// ノックバック方向
	/// </summary>
	Vector3 m_knockbackDirection;

	/// <summary>
	/// ノックバック力
	/// </summary>
	float m_knockBackForce;

	/// <summary>
	/// ジャンプ入力時間
	/// </summary>
	float m_jumpHoldTimer;

	/// <summary>
	/// 地面に着地しているか判定
	/// </summary>
	bool m_isOnGround;

	/// <summary>
	/// 1F前の地面着地状態
	/// </summary>
	bool m_prevIsOnGround;

	/// <summary>
	/// プレイヤーのメニュー
	/// </summary>
	GameMainMenu* m_pUIMenu;

};
