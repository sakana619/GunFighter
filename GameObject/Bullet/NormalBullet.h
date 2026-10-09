#pragma once
#include"../GameObject/Bullet/BulletBase.h"

/// <summary>
/// 通常の弾 (真っ直ぐ飛ぶ)
/// </summary>
class NormalBullet :public BulletBase
{

public:

	NormalBullet();
	~NormalBullet()override = default;

	void Update(float deltaTime)override;
	void Draw()override;
	void End()override;

	Type GetType()const { return Type::Normal; }

private:

	/// <summary>
	/// ヒットアニメーションの再生中か判定
	/// </summary>
	/// <returns></returns>
	bool IsPlayingHitAnim()const;


};
