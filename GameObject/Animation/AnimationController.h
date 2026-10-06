#pragma once
#include"../GameObject/Animation/Animation.h"
#include<vector>

struct Vector3;

class AnimationController
{

public:

	AnimationController(std::vector<std::vector<int>> modelHandle, std::vector<Animation::Data>animDataList, Vector3* position);
	~AnimationController() = default;

	/// <summary>
	/// アニメーション番号指定でアニメーションの再生
	/// </summary>
	/// <param name="animationIndex"></param>
	void PlayAnimation(int animationIndex);

	void Update(float deltaTime);
	void Draw(float scale, float angleRad, bool isReverseX = false);

	/// <summary>
	/// アニメーションの再生をしているか取得
	/// </summary>
	/// <returns></returns>
	bool GetIsPlaying()const { return m_isPlaying; }

	/// <summary>
	/// アニメーションの割り込み可能か取得
	/// </summary>
	/// <returns></returns>
	bool GetIsForcePlay()const { return m_currentData.isForcePlay; }

	int GetPlayingAnimIndex()const { return m_currentData.index; }

	/// <summary>
	/// 再生中のフレームを取得
	/// </summary>
	/// <returns></returns>
	int GetMotionFrame()const { return m_motionFrame; }

	/// <summary>
	/// アニメーションモデルの設定
	/// </summary>
	/// <param name="modelHandle"></param>
	void SetModelHandle(std::vector<std::vector<int>>modelHandle) { m_modelHandle = modelHandle; }

private:

	/// <summary>
	/// 再生後のアニメーションの再生
	/// </summary>
	/// <param name="animationIndex"></param>
	void PlayAfterEndPlayAnimation(int animationIndex);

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
	/// アニメーションデータ
	/// </summary>
	std::vector<Animation::Data> m_animDataList;

	/// <summary>
	/// 現在のアニメーションデータ
	/// </summary>
	Animation::Data m_currentData;

	/// <summary>
	/// フレームを切り替えるまでのタイマー
	/// </summary>
	float m_motionCounter;

	/// <summary>
	/// 再生中のアニメーションのフレーム
	/// </summary>
	int m_motionFrame;

	/// <summary>
	/// アニメーションが再生中かどうか
	/// </summary>
	bool m_isPlaying;

};
