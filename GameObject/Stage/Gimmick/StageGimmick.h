#pragma once

#include<vector>
#include<memory>
#include<functional>

class GimmickBase;
class GameObjectManager;

/// <summary>
/// ステージのギミック
/// </summary>
class StageGimmick
{

public:

	StageGimmick();
	~StageGimmick();

	void Update(float deltaTIme);
	void Draw();
	void End();

	void CheckCollision(GameObjectManager* pGameObjectMgr);

	/// <summary>
	/// マップの作成
	/// </summary>
	/// <param name="id"></param>
	void BuildGimmick(int id);

	const std::vector<std::unique_ptr<GimmickBase>>& GetObjects()const { return m_pObjects; }

private:

	std::vector<std::function<std::unique_ptr<GimmickBase>()>>m_pGimmickDataList;

	std::vector<std::unique_ptr<GimmickBase>>m_pObjects;

};
