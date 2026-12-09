#pragma once
#include"LoadData.h"
#include"DataConvert.h"
#include"../GameObject/Stage/Gimmick/GimmickData.h"
#include"../System/SoundFilePathData.h"

/// <summary>
/// データの割り振り
/// </summary>
namespace Data {

	template<typename T>
	struct FromData {

		static T Binding(const HeaderData& data) {
			static_assert(sizeof(T) == 0, "Binding定義されていない型");
			return T{};
		}

	};

	template<typename T>
	T Get(const HeaderData& data, const std::string& key) {

		auto it = data.find(key);

		if (it == data.end()) {

			//設定ミス
			assert(0 && "key not found");
			return T{};
		}

		//見つかったらvalueを変換して返す
		return Convert<T>(it->second);

	}

	template<>
	struct FromData<GimmickData> {
		static GimmickData Binding(const HeaderData& data) {

			GimmickData param;
			
			param.ID = Get<int>(data, "ID");
			param.posX = Get<float>(data, "PosX");
			param.posY = Get<float>(data, "PosY");

			return param;

		}

	};

	template<>
	struct FromData<SoundFilePathData> {
		static SoundFilePathData Binding(const HeaderData& data) {

			SoundFilePathData param;

			param.ID = Get<int>(data, "ID");
			param.filePath = Get<std::string>(data, "filePath");

			return param;

		}

	};

}
