#pragma once

/// <summary>
/// キャラクターの共通の情報をまとめる
/// </summary>
namespace Character {

	/// <summary>
	/// 種類
	/// </summary>
	enum class Type {
		Invalid = -1,
		Player,
		Enemy,
		Max,
	};

}
