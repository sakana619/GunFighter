#pragma once
#include"../GameObject/Animation/Animation.h"
#include<vector>

struct Vector3;

class AnimationController
{

public:

	AnimationController(std::vector<std::vector<int>> modelHandle, Vector3* position);
	~AnimationController() = default;

	void PlayAnimation(const Animation::Data& data);

	void Update(float deltaTime);

	void Draw(float scale, bool isReverseX);

	bool GetIsPlaying()const { return m_isPlaying; }

	bool GetIsForcePlay()const { return m_isForcePlay; }

	void SetModelHandle(std::vector<std::vector<int>>modelHandle) { m_modelHandle = modelHandle; }

private:

	/// <summary>
	/// アニメーションを再生させるモデルハンドル
	/// </summary>
	std::vector<std::vector<int>>m_modelHandle;

	/// <summary>
	/// キャラクターの座標
	/// </summary>
	Vector3* m_pCharacterPos;

	/// <summary>
	/// 現在再生中のアニメーション
	/// </summary>
	int m_index;

	/// <summary>
	/// フレームを切り替えるまでのタイマー
	/// </summary>
	float m_motionCounter;

	/// <summary>
	/// 再生中のアニメーションのフレーム
	/// </summary>
	int m_motionFrame;

	/// <summary>
	/// 再生中のアニメーションがループするか
	/// </summary>
	bool m_isLoop;

	/// <summary>
	/// アニメーションが再生中かどうか
	/// </summary>
	bool m_isPlaying;

	/// <summary>
	/// 割り込み不可かどうか
	/// </summary>
	bool m_isForcePlay;

};
