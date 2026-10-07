#include "AnimationController.h"

#include"DxLib.h"
#include"../System/Game.h"
#include"../Utility/Vector3.h"

namespace {

	constexpr float FRAME_CHANGE_TIME_SEC = 0.2f;

}

AnimationController::AnimationController(std::vector<std::vector<int>> modelHandle, std::vector<Animation::Data>animDataList, Vector3* position) :
	m_modelHandle(modelHandle),
	m_pCharacterPos(position),
	m_animDataList(animDataList),
	m_currentData(),
	m_motionCounter(0),
	m_motionFrame(0),
	m_isPlaying(false)
{
}

void AnimationController::PlayAnimation(int animationIndex)
{

	//割り込み再生できないアニメーションが再生されていたら即時return
	if (m_currentData.isForcePlay && m_isPlaying) return;

	//同じアニメーションが再生中なら即時return
	if (m_currentData.index == animationIndex && m_isPlaying) return;

	//再生時間をリセット
	m_motionCounter = 0;
	m_motionFrame = 0;

	//再生中に設定
	m_isPlaying = true;

	//アニメーションデータの設定
	m_currentData = m_animDataList[animationIndex];

}

void AnimationController::Update(float deltaTime)
{

	//再生していなければ即時return
	if (!m_isPlaying) return;

	m_motionCounter += deltaTime;

	//フレーム切り替えのタイミングになったら
	if (m_motionCounter >= FRAME_CHANGE_TIME_SEC) {
		//リセット
		m_motionCounter = 0;
		//アニメーションの切り替え
		m_motionFrame++;

	}

	//次のアニメーションがなければ
	if (m_motionFrame >= m_modelHandle[m_currentData.index].size() || m_modelHandle[m_currentData.index][m_motionFrame] == -1) {

		//次のアニメーションがなければアニメーションの終了
		if (m_currentData.afterEndPlayAnimIndex == -1) {
			m_isPlaying = false;
			return;
		}

		//再生終了後に再生するアニメーション番号と再生中のアニメーション番号が一致していればtrue
		bool isLoop = m_currentData.index == m_currentData.afterEndPlayAnimIndex;

		if (isLoop) {
			m_motionCounter = 0;
			m_motionFrame = 0;
		}
		else {
			PlayAfterEndPlayAnimation(m_animDataList[m_currentData.afterEndPlayAnimIndex].index);
		}

	}

}

void AnimationController::Draw(float scale, float angleRad, bool isReverseX)
{

	if (!m_isPlaying)return;

	DrawRotaGraph(m_pCharacterPos->x, m_pCharacterPos->y, scale, angleRad, m_modelHandle[m_currentData.index][m_motionFrame], TRUE, isReverseX);

}

void AnimationController::StopAnimation()
{
	//再生時間をリセット
	m_motionCounter = 0;
	m_motionFrame = 0;
	//再生を終了
	m_isPlaying = false;

}

int AnimationController::GetPlayingAnimIndex() const
{
	//再生中なら再生中の番号、再生していなかったら不正値
	return m_isPlaying ? m_currentData.index : -1;
}

void AnimationController::PlayAfterEndPlayAnimation(int animationIndex)
{

	//再生時間をリセット
	m_motionCounter = 0;
	m_motionFrame = 0;

	//再生中に設定
	m_isPlaying = true;

	//アニメーションデータの設定
	m_currentData = m_animDataList[animationIndex];

}
