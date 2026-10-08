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
	/// 点滅の開始
	/// </summary>
	/// <param name="duration"></param>
	void StartBlink(float duration);

	/// <summary>
	/// アニメーションの再生を終了
	/// </summary>
	void StopAnimation();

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

	/// <summary>
	/// 再生中のアニメーション番号取得
	/// </summary>
	/// <returns></returns>
	int GetPlayingAnimIndex()const;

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

	/// <summary>
	/// アニメーションのフレームを設定
	/// </summary>
	/// <param name="motionFrame"></param>
	void SetMotionFrame(int motionFrame) { m_motionFrame = motionFrame; }

private:

	void UpdateAnimation(float deltaTime);

	/// <summary>
	/// 点滅処理の更新
	/// </summary>
	/// <param name="deltaTime"></param>
	void UpdateBlink(float deltaTime);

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

	/// <summary>
	/// 残り点滅時間
	/// </summary>
	float m_remainingBlinkSec;

	/// <summary>
	/// 点滅時間
	/// </summary>
	float m_blinkTimerSec;

	/// <summary>
	/// 描画するかしないか判定
	/// </summary>
	bool m_isDraw;

};
