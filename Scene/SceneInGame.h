#pragma once
#include"../Scene/SceneBase.h"

#include<memory>

class Player;
class Camera;


class SceneInGame :public SceneBase
{

public:

	SceneInGame();
	~SceneInGame() = default;

	void Init()override;
	SceneBase* Update(float deltaTime)override;
	void Draw()override;
	void End()override;

private:

	Player* m_pPlayer;

	std::unique_ptr<Camera>m_pCamera;

};
