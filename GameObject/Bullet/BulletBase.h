#pragma once
#include"../GameObject/GameObject.h"
#include"../GameObject/Character/Character.h"
#include"../GameObject/Animation/Animation.h"
#include"../GameObject/Animation/AnimationController.h"

#include<vector>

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
		GameObject* other,
		const Collision::Result result,
		const CollisionData& myData,
		const CollisionData& otherData)override;

	/// <summary>
	/// 弾の発射
	/// </summary>
	/// <param name="ownerCharacter"></param>
	/// <param name="moveAngleRad"></param>
	virtual void Shoot(const CharacterBase* ownerCharacter, const Vector3& spawnPos, float moveAngleRad);

private:

	/// <summary>
	/// ヒットアニメーションの再生中か判定
	/// </summary>
	/// <returns></returns>
	bool IsPlayingHitAnim()const;

private:

	/// <summary>
	/// 所有者
	/// </summary>
	Character::Type m_owner;

	/// <summary>
	/// 攻撃力
	/// </summary>
	int m_attackPower;

	/// <summary>
	/// 弾の画像
	/// </summary>
	std::vector<std::vector<int>>m_graphHandle;

	/// <summary>
	/// アニメーションのコントローラー
	/// </summary>
	std::unique_ptr<AnimationController> m_animController;
	/// <summary>
	/// アニメーションのデータ
	/// </summary>
	std::vector<Action::Data>m_animData;

	/// <summary>
	/// 経過時間
	/// </summary>
	float m_elapsedTimeSec;

	/// <summary>
	/// 移動速度
	/// </summary>
	float m_moveSpeed;

	/// <summary>
	/// 進行角度 (ラジアン角)
	/// </summary>
	float m_moveAngleRad;

};
