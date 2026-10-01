#pragma once

#include<vector>
#include<array>
#include"../GameObject/Character/Character.h"

/// <summary>
/// 弾の画像の管理クラス
/// </summary>
class BulletResourceManager
{

public:

	static BulletResourceManager& GetInstance();

	/// <summary>
	/// 指定したタイプの画像を入手
	/// </summary>
	/// <param name="type"></param>
	/// <returns></returns>
	std::vector<std::vector<int>> GetGraphHandle(Character::Type type);

	/// <summary>
	/// 画像の読み込みを行う
	/// </summary>
	void LoadGraphHandle();

	/// <summary>
	/// 画像の破棄を行う
	/// </summary>
	void DeleteGraphHandle();

private:

	BulletResourceManager();
	~BulletResourceManager() = default;

	// コピー禁止
	BulletResourceManager(const BulletResourceManager&) = delete;
	// コピー代入禁止
	BulletResourceManager& operator=(const BulletResourceManager&) = delete;
	// ムーブ禁止
	BulletResourceManager(BulletResourceManager&&) = delete;
	// ムーブ代入禁止
	BulletResourceManager& operator=(const BulletResourceManager&&) = delete;

private:

	/// <summary>
	/// 弾のアニメーションのエイリアス
	/// </summary>
	using BulletGraph = std::vector<std::vector<int>>;

	/// <summary>
	/// キャラクターの弾のアニメーションリスト
	/// </summary>
	std::array<BulletGraph, static_cast<int>(Character::Type::Max)>m_graphList;

};
