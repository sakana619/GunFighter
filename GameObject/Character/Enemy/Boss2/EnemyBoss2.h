#pragma once
#include"../GameObject/Character/Enemy/EnemyBase.h"

class Boss2StateMachine;
struct BulletData;
class BarrierGeneratorGimmick_02;
class GameObjectManager;
class Barrier;

class EnemyBoss2 :public EnemyBase
{

public:

	EnemyBoss2(Player* pPlayer, BulletManager* pBulletMgr, GameMainMenu* pGameMainMenu);
	~EnemyBoss2()override = default;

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

	bool IsFinishedDeathEffect()override;

	void GenerateBarrier(GameObjectManager* pGameObjectManager, std::vector<BarrierGeneratorGimmick_02*> pBarrierGeneratorList);

	/// <summary>
	/// プレイヤーの取得
	/// </summary>
	/// <returns></returns>
	const Player* GetPlayer()const { return m_pPlayer; }

	void PlayAnimation(Animation::Boss2Animation playAnim);

	void Shoot(const BulletData& bulletData, const Vector3& spawnPos, float moveAngleRad);

private:

	void InitAnimation();

	/// <summary>
	/// バリアの更新処理
	/// </summary>
	/// <param name="deltaTime"></param>
	void UpdateBarrier(float deltaTime);

private:

	std::unique_ptr<Boss2StateMachine>m_stateMachine;

	/// <summary>
	///	バリア生成ギミックへの参照
	/// </summary>
	std::vector<BarrierGeneratorGimmick_02*>m_pBarrierGeneratorList;

	/// <summary>
	/// バリア
	/// </summary>
	Barrier* m_pBarrier;

};
