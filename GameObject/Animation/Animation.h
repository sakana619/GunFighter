#pragma once

namespace Action {

	/// <summary>
	/// プレイヤーのアニメーション状態
	/// </summary>
	enum class PlayerAction {

		Idle = 0,
		Run,
		Shoot,
		Jump,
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
		Jump,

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
