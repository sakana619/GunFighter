#include "AnimationController.h"

#include"DxLib.h"
#include"../System/Game.h"
#include"../Utility/Vector3.h"

namespace {

	constexpr float FRAME_CHANGE_TIME_SEC = 0.1f;

}

AnimationController::AnimationController(std::vector<std::vector<int>> modelHandle, Vector3* position) :
	m_modelHandle(modelHandle),
	m_pCharacterPos(position),
	m_index(-1),
	m_motionCounter(0),
	m_motionFrame(0),
	m_isLoop(false),
	m_isPlaying(false),
	m_isForcePlay(false)
{
}

void AnimationController::PlayAnimation(const Animation::Data& data)
{

	//割り込み再生できないアニメーションが再生されていたら即時return
	if (m_isForcePlay && m_isPlaying) return;

	//同じアニメーションが再生中なら即時return
	if (m_index == data.index && m_isPlaying) return;

	//アニメーションの設定
	m_index = data.index;

	//再生時間をリセット
	m_motionCounter = 0;
	m_motionFrame = 0;

	//ループ設定を更新
	m_isLoop = data.isLoop;

	//再生中に設定
	m_isPlaying = true;

	//割り込み不可の設定
	m_isForcePlay = data.isForcePlay;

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
	if (m_motionFrame >= m_modelHandle[m_index].size() || m_modelHandle[m_index][m_motionFrame] == -1) {
		//ループアニメーションなら
		if (m_isLoop) {

			m_motionFrame = 0;
			m_motionCounter = 0;

		}
		//ループアニメーションじゃなければ
		else {

			m_motionFrame = 0;
			m_isPlaying = false;
			m_isForcePlay = false;

		}

	}

}

void AnimationController::Draw(float scale, bool isReverseX)
{

	DrawRotaGraph(m_pCharacterPos->x, m_pCharacterPos->y, scale, 0.0f, m_modelHandle[m_index][m_motionFrame], TRUE, isReverseX);

}
