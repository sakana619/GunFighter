#pragma once
#include"../GameObject/GameObject.h"

#include<vector>
#include"../GameObject/Character/Character.h"
#include"../GameObject/Animation/Animation.h"
#include"../GameObject/Animation/AnimationController.h"

/// <summary>
/// キャラクターの基底クラス
/// </summary>
class CharacterBase :public GameObject
{

public:

	CharacterBase();
	virtual ~CharacterBase()override = default;

	virtual void Init()override = 0;
	virtual void Update(float deltaTime)override = 0;
	virtual void Draw()override = 0;
	virtual void End()override;

	/// <summary>
	/// 衝突結果の解決を行う
	/// </summary>
	/// <param name="result"></param>
	/// <param name="myData"></param>
	/// <param name="otherData"></param>
	/// <param name="other"></param>
	virtual void ResolveCollision(
		GameObject* other,
		const Collision::Result result,
		const CollisionData& myData,
		const CollisionData& otherData)override = 0;

	virtual void Damage(int damage, Vector3 knockDirection = Vector3::Zero)override = 0;

	virtual Character::Type GetCharacterType()const override = 0;

	virtual bool GetIsDownwardInput()const { return false; }

	int GetHP()const { return m_hp; }

	bool IsDead()const { return m_isDead; }

	/// <summary>
	/// 角度指定で方向を設定
	/// </summary>
	/// <param name="angleRad"></param>
	void SetDirectionFromAngle(float angleRad);

protected:

	/// <summary>
	/// 画像
	/// </summary>
	std::vector<std::vector<int>>m_graphHandle;

	/// <summary>
	/// アニメーション管理
	/// </summary>
	std::unique_ptr<AnimationController>m_animController;

	/// <summary>
	/// アニメーションのデータ
	/// </summary>
	std::vector<Animation::Data>m_animData;

	enum Direction {

		Right = 0,
		Left = 1

	};

	Direction m_direction;

	/// <summary>
	/// 落下速度
	/// </summary>
	float m_fallSpeed;

	/// <summary>
	/// 体力
	/// </summary>
	int m_hp;

	/// <summary>
	/// 死亡しているか
	/// </summary>
	bool m_isDead;

};
