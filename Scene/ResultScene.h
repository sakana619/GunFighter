#pragma once
#include"../Scene/SceneBase.h"

/// <summary>
/// リザルトシーン
/// </summary>
class ResultScene :public SceneBase
{

	enum class Type {
		Clear,
		GameOver,
	};

public:

	ResultScene(Type result);
	~ResultScene()override = default;


};
