#pragma once

#include<memory>

class GameObjectManager;
class Map;

/// <summary>
/// マップとギミックを管理するクラス
/// </summary>
class Stage
{

public:

	Stage();
	~Stage() = default;

	void Draw();

	void CheckCollision(GameObjectManager* pGameObjectMgr);

	/// <summary>
	/// ID指定でステージを作る
	/// </summary>
	/// <param name="id"></param>
	/// <param name="pGameObjectManager"></param>
	void BuildStage(int id,GameObjectManager* pGameObjectManager);

	/// <summary>
	/// ステージの終了処理
	/// </summary>
	void End();

private:

	std::unique_ptr<Map>m_pMap;

};
