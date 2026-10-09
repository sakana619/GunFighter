#pragma once
#include"../Scene/SceneBase.h"

#include<memory>

class ResultMenu;

/// <summary>
/// リザルトシーン
/// </summary>
class ResultScene :public SceneBase
{

public:

	enum class Type {
		Clear,
		GameOver,
	};

public:

	ResultScene(Type result);
	~ResultScene()override = default;

	void Init()override;
	SceneBase* Update(float deltaTime)override;
	void Draw()override;
	void End()override;

private:

	std::unique_ptr<ResultMenu>m_pMenu;

};
