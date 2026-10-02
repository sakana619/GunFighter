#pragma once
#include<string>
#include<cassert>
#include"../GameObject/Stage/Map/MapTIle.h"

namespace Data {

	/// <summary>
	/// 読み込んだデータを変換する
	/// </summary>
	/// <typeparam name="T"></typeparam>
	/// <param name="str"></param>
	/// <returns></returns>
	template<typename T>
	T Convert(const std::string& str) {

		return T{};
	}

	/// <summary>
	/// intに変換
	/// </summary>
	/// <param name="str"></param>
	/// <returns></returns>
	template<>
	inline int Convert<int>(const std::string& str) {
		return std::stoi(str);
	}

	/// <summary>
	/// floatに変換
	/// </summary>
	/// <param name="str"></param>
	/// <returns></returns>
	template<>
	inline float Convert<float>(const std::string& str) {
		return std::stof(str);
	}

	/// <summary>
	/// doubleに変換
	/// </summary>
	/// <param name="str"></param>
	/// <returns></returns>
	template<>
	inline double Convert<double>(const std::string& str) {
		return std::stod(str);
	}

	/// <summary>
	/// boolに変換
	/// </summary>
	/// <param name="str"></param>
	/// <returns></returns>
	template<>
	inline bool Convert<bool>(const std::string& str) {
		if (str == "false" || str == "0")return false;
		if (str == "true" || str == "1")return true;

		assert(false && "Convert<bool> ");
		return false;
	}

	/// <summary>
	/// stringに変換
	/// </summary>
	/// <param name="str"></param>
	/// <returns></returns>
	template<>
	inline std::string Convert<std::string>(const std::string& str) {
		return str;
	}

	/// <summary>
	/// MapTileに変換
	/// </summary>
	/// <param name="str"></param>
	/// <returns></returns>
	template<>
	inline MapTile Convert<MapTile>(const std::string& str) {
		//int型に変換
		int tileID = Convert<int>(str);

		//値が不正かチェック
		if (tileID <= -1) {
			tileID = -1;
		}
		else if (tileID >= static_cast<int>(MapTile::Max)) {
			tileID = -1;
		}
		//値が不正なら警告
		assert(tileID != -1 && "tileID is invalid");

		return static_cast<MapTile>(tileID);

	}

}
