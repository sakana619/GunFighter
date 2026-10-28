#pragma once
#include"../GameObject/GameObject.h"

#include<vector>
#include<memory>
#include<type_traits>

class GameObjectManager
{

public:

	GameObjectManager();
	~GameObjectManager();

	void Update(float deltaTime);
	void Draw();

	void End();

	/// <summary>
	/// GameObject同士の当たり判定を行う
	/// </summary>
	void CheckCollision();

	/// <summary>
	/// ゲームオブジェクトの生成を行う
	/// </summary>
	/// <typeparam name="T"></typeparam>
	/// <typeparam name="...Args"></typeparam>
	/// <param name="...args"></param>
	/// <returns></returns>
	template<class T, class... Args>
	T* CreateObject(Args&&... args);

	template<class T>
	T* SearchObject();

	/// <summary>
	/// 全ての指定されたオブジェクトを探す (処理が重いので初期化時に使用)
	/// </summary>
	/// <typeparam name="T"></typeparam>
	/// <returns></returns>
	template<class T>
	std::vector<T*> SearchAllObjects();

	/// <summary>
	/// 管理しているオブジェクトの取得
	/// </summary>
	/// <returns></returns>
	const std::vector<std::unique_ptr<GameObject>>& GetObjcts()const { return m_pObjects; }

private:

	/// <summary>
	/// 管理しているゲームオブジェクト
	/// </summary>
	std::vector<std::unique_ptr<GameObject>>m_pObjects;

};

template<class T, class ...Args>
inline T* GameObjectManager::CreateObject(Args && ...args)
{
	//GameObjectを継承しているか確認
	static_assert(std::is_base_of<GameObject, T>::value, "");

	auto obj = std::make_unique<T>(std::forward<Args>(args)...);

	obj->Init();

	T* rawPtr = obj.get();

	//スマートポインタをm_objectsに登録
	m_pObjects.push_back(std::move(obj));

	return rawPtr;

}

template<class T>
inline T* GameObjectManager::SearchObject()
{
	//GameObjectを継承しているか確認
	static_assert(std::is_base_of<GameObject, T>::value, "");

	for (const auto& object : m_pObjects) {
		//探しているクラスにキャスト
		T* check = dynamic_cast<T*>(object.get());
		//キャストが成功したオブジェクトを返す
		if (check)return check;

	}

	//見つからなかったのでnullptrを返す
	return nullptr;

}

template<class T>
inline std::vector<T*> GameObjectManager::SearchAllObjects()
{

	//GameObjectを継承しているか確認
	static_assert(std::is_base_of<GameObject, T>::value, "");

	std::vector<T*>res;

	for (const auto& object : m_pObjects) {
		//探しているクラスにキャスト
		T* check = dynamic_cast<T*>(object.get());
		//キャストが成功したオブジェクトを追加
		if (check)res.push_back(check);

	}

	return res;

}
