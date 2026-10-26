#pragma once

namespace Animation {

	/// <summary>
	/// プレイヤーのアニメーション状態
	/// </summary>
	enum class PlayerAction {

		Idle = 0,
		Run,
		Shoot,
		RunShoot,
		Jump,
		Knockback,
		Dead,

		Max,

	};

	enum class BulletAnimation {
		Normal,
		Hit,
		Max
	};

	enum class Boss1Animation {
		Shoot,
		Death,
		Move,
		Idle,

		Max,
	};

	enum class Boss2Animation {
		Idle,
		Run,
		Jump,
		Fall,
		Death,

		Max,
	};

	/// <summary>
	/// アニメーション情報をまとめたデータ
	/// </summary>
	struct Data {
		int index;					//アニメーション番号
		int afterEndPlayAnimIndex;	//再生終了後に再生するアニメーション番号
		bool isForcePlay;			//割り込み可能か
	};

}
