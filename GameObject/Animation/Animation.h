#pragma once

namespace Animation {

	/// <summary>
	/// プレイヤーのアニメーション状態
	/// </summary>
	enum class PlayerAction {

		Idle = 0,
		Run,
		Shoot,
		Jump,
		Attack,
		Dead,

		Max,

	};

	enum class BulletAnimation {
		Normal,
		Hit,
		Max
	};

	enum class Boss1Action {
		Shoot,

		Max,
	};

	/// <summary>
	/// アニメーション情報をまとめたデータ
	/// </summary>
	struct Data {
		int index;			//アニメーション番号
		bool isLoop;		//ループするか
		bool isForcePlay;	//割り込み可能か
	};

}
