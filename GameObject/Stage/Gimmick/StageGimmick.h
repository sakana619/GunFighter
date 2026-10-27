#pragma once

#include<vector>
#include<memory>

class GimmickBase;
class GameObjectManager;

/// <summary>
/// ステージのギミック
/// </summary>
class StageGimmick
{

	StageGimmick();
	~StageGimmick() = default;

	void Draw();
	void End();

	void CheckCollision(GameObjectManager* pGameObjectMgr);

	/// <summary>
	/// マップの作成
	/// </summary>
	/// <param name="id"></param>
	void BuildGimmick(int id);

private:

	std::vector<std::unique_ptr<GimmickBase>>m_pGimmickDataList;

	std::vector<std::unique_ptr<GimmickBase>>m_pObjects;

};
