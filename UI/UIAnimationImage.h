#pragma once
#include"../UI/UIImage.h"

#include<vector>

/// <summary>
/// イメージUIのアニメーション
/// </summary>
class UIAnimationImage :public UIImage
{

public:

	UIAnimationImage();
	UIAnimationImage(std::vector<int> imageList);
	~UIAnimationImage()override = default;

	void Init();
	void Update(float deltaTime);
	void Draw();
	void End();

	void SetImage(std::vector<int> imageList) { m_imageList = imageList; }

private:

	/// <summary>
	/// アニメーション画像のリスト
	/// </summary>
	std::vector<int>m_imageList;

	/// <summary>
	/// 表示しているフレーム
	/// </summary>
	int m_imageFrame;

	/// <summary>
	/// フレーム変更までの時間
	/// </summary>
	float m_frameChangeTimerSec;

};
