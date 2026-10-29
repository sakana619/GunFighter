#pragma once
#include"../GameObject/Stage/Gimmick/GimmickBase.h"

class UIGauge;

/// <summary>
/// ボスのバリアを生成するギミック
/// </summary>
class BarrierGeneratorGimmick_02: public GimmickBase
{

public:

	BarrierGeneratorGimmick_02();
	~BarrierGeneratorGimmick_02()override = default;

	void Init()override;
	void Update(float deltaTime)override;
	void Draw()override;
	void End()override;

	void ResolveCollision(
		GameObject* other,
		const Collision::Result result,
		const CollisionData& myData,
		const CollisionData& otherData)override;

	/// <summary>
	/// 有効か取得
	/// </summary>
	/// <returns></returns>
	bool IsEffective()const { return m_state == State::Effective; }

private:

	void OnHitPlayer(Player* pPlayer, const CollisionData& playerCollisionData, const CollisionData& myData)override {};

	void HitToCharacter(CharacterBase* pHitCharacter, const CollisionData& characterCollisionData, const CollisionData& myData)override {};

	void UpdateActivate(float deltaTime);

	void DrawActivateTimeGauge();

	void Damage(int damage);

private:

	/// <summary>
	/// 有効、無効をもつ
	/// </summary>
	enum class State {
		Effective,	//ギミックの有効時
		Broken,		//ギミックの無効時
		Max
	};

	State m_state;

	/// <summary>
	/// 耐久値
	/// </summary>
	int m_hp;

	/// <summary>
	/// 再起動までの時間
	/// </summary>
	float m_activateTimer;

	/// <summary>
	/// 再起動までの時間のUI
	/// </summary>
	std::unique_ptr<UIGauge>m_pActivateTimeGauge;

};
