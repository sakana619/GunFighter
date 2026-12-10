#pragma once

#include<string>

namespace SoundFilePathDataConst {

	/// <summary>
	/// SEのID設定はID100番から行う
	/// </summary>
	constexpr int SE_ID_OFF_SET = 100;

}

/// <summary>
/// 音のリソースのファイルパス設定用のデータ
/// </summary>
struct SoundFilePathData {

	/// <summary>
	/// 識別用のID
	/// </summary>
	int ID;

	/// <summary>
	/// リソースのファイルパス
	/// </summary>
	std::string filePath;

};
