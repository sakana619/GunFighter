#pragma once
#include"../GameObject/GameObject.h"
#include"../GameObject/Bullet/BulletData.h"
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

	void Init();
	virtual void Update(float deltaTime)override = 0;
	virtual void Draw()override = 0;
	virtual void End()override;

	void ResolveCollision(
		GameObject* other,
		const Collision::Result result,
		const CollisionData& myData,
		const CollisionData& otherData)override;

	/// <summary>
	/// 弾の発射
	/// </summary>
	/// <param name="bulletData"></param>
	/// <param name="spawnPos"></param>
	/// <param name="moveAngleRad"></param>
	virtual void Shoot(const BulletData& bulletData, const Vector3& spawnPos, float moveAngleRad);

	/// <summary>
	/// 衝突時の処理
	/// </summary>
	void ExecuteOnHit();

	/// <summary>
	/// BulletDataの取得
	/// </summary>
	/// <returns></returns>
	const BulletData& GetData()const { return m_data; }

	bool IsHit()const { return m_isHit; }

private:

	void SetCollisionSize();

protected:

	/// <summary>
	/// 衝突したか判定
	/// </summary>
	bool m_isHit;

	/// <summary>
	/// 弾のデータ
	/// </summary>
	BulletData m_data;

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
	std::vector<Animation::Data>m_animData;

	/// <summary>
	/// 経過時間
	/// </summary>
	float m_elapsedTimeSec;

	/// <summary>
	/// 進行角度 (ラジアン角)
	/// </summary>
	float m_moveAngleRad;

};
