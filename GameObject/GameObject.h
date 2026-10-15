#pragma once
#include"../GameObject/Component/Transform.h"
#include"../GameObject/Component/Collision.h"
#include"../GameObject/Character/Character.h"
#include<memory>
#include<vector>

class Player;

/// <summary>
/// 全オブジェクトが持つ機能を持ったクラス
/// </summary>
class GameObject
{

public:

	/// <summary>
	/// 衝突判定時に何と当たったか判定をするタグ
	/// </summary>
	enum class CollisionTag {
		Invalid = -1,
		Player,
		Enemy,
		Bullet,
		Map,
		Gimmick,
	};

	/// <summary>
	/// コリジョンのどれに当たったか
	/// </summary>
	enum class CollisionType {
		Body,	//本体
		Foot,	//足元
		Sensor,	//当たっているか調べる (コリジョンの衝突を処理しない)
		Ignore
	};

public:

	/// <summary>
	/// 当たり判定に必要なコリジョン情報
	/// </summary>
	struct CollisionData {
		std::unique_ptr<Collision::Shape> shape;
		CollisionType type;
	};

public:

	GameObject();
	virtual ~GameObject() = default;

	/// <summary>
	/// 初期化
	/// </summary>
	virtual void Init() = 0;

	/// <summary>
	/// 更新
	/// </summary>
	virtual void Update(float deltaTime) = 0;

	/// <summary>
	/// 描画
	/// </summary>
	virtual void Draw();

	/// <summary>
	/// 終了処理
	/// </summary>
	virtual void End();

	/// <summary>
	/// デバック描画
	/// </summary>
	virtual void DebugDraw();

	/// <summary>
	/// コリジョン追加
	/// </summary>
	/// <param name="shape"></param>
	/// <param name="type"></param>
	void AddCollision(std::unique_ptr<Collision::Shape> shape, CollisionType type);

	/// <summary>
	/// コリジョン衝突結果の解決
	/// </summary>
	/// <param name="result"></param>
	/// <param name="myData"></param>
	/// <param name="otherData"></param>
	/// <param name="other"></param>
	virtual void ResolveCollision(
		GameObject* other,
		const Collision::Result result,
		const CollisionData& myData,
		const CollisionData& otherData) = 0;

	virtual void OnHitPlayer(Player* pPlayer, const CollisionData& playerCollisionData, const CollisionData& myData) {};

	virtual void Damage(int damage, Vector3 knockDirection = Vector3::Zero) {};

	virtual Character::Type GetCharacterType()const { return Character::Type::Invalid; }

	/// <summary>
	/// 座標を取得
	/// </summary>
	/// <returns></returns>
	const Vector3& GetPosition()const { return m_transform.position; }

	/// <summary>
	/// アクティブ状態を取得
	/// </summary>
	/// <returns></returns>
	bool IsActive()const { return m_isActive; }

	/// <summary>
	/// 自身のコリジョンのデータ全ての取得
	/// </summary>
	/// <returns></returns>
	const std::vector<CollisionData>& GetCollisionData()const { return m_collisions; }

	/// <summary>
	/// コリジョンタグを取得
	/// </summary>
	/// <returns></returns>
	virtual CollisionTag GetCollisionTag()const { return m_collisionTag; }

	/// <summary>
	/// キャラクターか判定
	/// </summary>
	/// <returns>キャラクターならtrue</returns>
	bool IsCharacter()const;

	void SetPosition(const Vector3& position);

	void SetActive(bool active) { m_isActive = active; }

protected:

	/// <summary>
	/// 位置、回転、拡縮を管理する構造体
	/// </summary>
	Transform m_transform;

	/// <summary>
	/// アクティブ状態
	/// </summary>
	bool m_isActive;

	/// <summary>
	/// 自身のコリジョン
	/// </summary>
	std::vector<CollisionData>m_collisions;

	/// <summary>
	/// 衝突時の判定に使うタグの管理
	/// </summary>
	CollisionTag m_collisionTag;

};
