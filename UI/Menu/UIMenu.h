#pragma once

#include<vector>
#include<memory>
#include<type_traits>

class UIBase;

/// <summary>
/// UIを管理しているメニューの基底クラス
/// </summary>
class UIMenu
{

public:

	UIMenu();
	virtual ~UIMenu() = default;

	virtual void Init() = 0;
	virtual void Update(float deltaTime);
	virtual void Draw();
	virtual void End();

	/// <summary>
	/// メニューを表示
	/// </summary>
	virtual void Open();

	/// <summary>
	/// メニューを非表示
	/// </summary>
	virtual void Close();

protected:

	/// <summary>
	/// UIの管理下に追加
	/// </summary>
	/// <typeparam name="T"></typeparam>
	/// <typeparam name="...Args"></typeparam>
	/// <param name="...args"></param>
	/// <returns></returns>
	template<class T,class... Args>
	T* AddUI(Args&&... args);

protected:


	/// <summary>
	/// アクティブ状態
	/// </summary>
	bool m_isActive;

private:

	/// <summary>
	/// 管理しているUI
	/// </summary>
	std::vector<std::unique_ptr<UIBase>>m_uiList;

};

template<class T, class ...Args>
inline T* UIMenu::AddUI(Args && ...args)
{
	//継承しているかチェック
	static_assert(std::is_base_of<T, UIBase>::value == false, "UIBaseを継承していません");

	//UIの作成
	auto newUI = std::make_unique<T>(std::forward<Args>(args)...);
	//返すポインタ
	T* resPtr = newUI.get();

	//初期化
	newUI->Init();

	//管理下に追加
	m_uiList.push_back(std::move(newUI));

	//追加したUIのポインタを返す
	return resPtr;

}
