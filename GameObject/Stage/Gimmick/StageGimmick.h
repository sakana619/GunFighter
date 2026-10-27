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

	/// <summary>
	/// マップの作成
	/// </summary>
	/// <param name="stageID"></param>
	void BuildGimmick(int stageID, GameObjectManager* pGameObjectManager);

	const std::vector<GimmickBase*>& GetObjects()const { return m_pObjects; }

private:

	std::vector<std::function<GimmickBase* (GameObjectManager* pGameObjectManager)>>m_createGimmick;

	std::vector<GimmickBase*>m_pObjects;

};
