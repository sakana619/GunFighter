#pragma once

namespace Animation {

	/// <summary>
	/// プレイヤーのアニメーション状態
	/// </summary>
	enum class PlayerAnimation {

		Idle = 0,
		Run,
		Jump,
		Attack,
		Dead,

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
