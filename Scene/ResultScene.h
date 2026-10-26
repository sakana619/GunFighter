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

	enum class Reason {
		Clear,
		GameOver,
	};

public:

	ResultScene(Reason result,int stageID);
	~ResultScene()override = default;

	void Init()override;
	SceneBase* Update(float deltaTime)override;
	void Draw()override;
	void End()override;

private:

	Reason m_reason;

	int m_stageID;

	std::unique_ptr<ResultMenu>m_pMenu;

};
