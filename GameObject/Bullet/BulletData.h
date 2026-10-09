#pragma once
#include"../GameObject/Character/Character.h"

/// <summary>
/// 弾の持つ情報を持つ構造体
/// </summary>
struct BulletData
{
	/// <summary>
	/// 与えるダメージ量
	/// </summary>
	int damage;

	/// <summary>
	/// 速度
	/// </summary>
	float speed;

	/// <summary>
	/// 弾の拡大率
	/// </summary>
	float scale;

	/// <summary>
	/// 使用者
	/// </summary>
	Character::Type owner;

};
