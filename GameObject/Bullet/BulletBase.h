#pragma once
#include"../GameObject/GameObject.h"
#include"../GameObject/Character/Character.h"
#include"../GameObject/Character/AnimationController.h"

class CharacterBase;

/// <summary>
/// 弾の基底クラス
/// </summary>
class BulletBase :public GameObject
{

public:

	BulletBase();
	virtual ~BulletBase()override = default;

	virtual void Init()override;
	virtual void Update(float deltaTime)override;
	virtual void Draw()override;
	virtual void End()override;

	void ResolveCollision(
		const Collision::Result result,
		const CollisionData& myData,
		const CollisionData& otherData,
		CollisionTag other)override;

	/// <summary>
	/// 弾の発射
	/// </summary>
	/// <param name="ownerCharacter"></param>
	/// <param name="moveAngleRad"></param>
	virtual void Shoot(const CharacterBase* ownerCharacter, float moveAngleRad);

	/// <summary>
	/// アクティブ状態の取得
	/// </summary>
	/// <returns></returns>
	bool IsActive() { return m_isActive; }

	void SetActive(bool active) { m_isActive = active; }

private:

	enum class State {
		Normal,
		Hit,
	};

	State m_state;

	/// <summary>
	/// アクティブ状態
	/// </summary>
	bool m_isActive;

	/// <summary>
	/// 所有者
	/// </summary>
	Character::Type m_owner;

	/// <summary>
	/// 弾の画像
	/// </summary>
	std::vector<std::vector<int>>m_graphHandle;

	std::unique_ptr<AnimationController> m_animController;

	/// <summary>
	/// 移動速度
	/// </summary>
	float m_moveSpeed;

	/// <summary>
	/// 進行角度 (ラジアン角)
	/// </summary>
	float m_moveAngleRad;

};
