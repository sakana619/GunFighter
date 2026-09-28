#include "Camera.h"

#include<DxLib.h>
#include"../System/Game.h"

namespace {

	//カメラの補間
	constexpr float kFollowLatency = 0.1f;

}

Camera::Camera(const Vector3* pTargetPosition) :
	m_position(Vector3::Zero),
	m_pTargetPos(pTargetPosition),
	m_state(State::Follow),
	m_worldScreen(-1)
{
}

void Camera::Update() 
{

	switch (m_state) {

	case State::Follow:

		//カメラの移動　補間
		m_position.x = (m_pTargetPos->x - m_position.x) * kFollowLatency + m_position.x;
		m_position.y = (m_pTargetPos->y - m_position.y) * kFollowLatency + m_position.y;

		break;

	case State::Damage:
		break;
	}

}

void Camera::Draw()
{

	//ワールドスクリーンからカメラの注視点に合わせたものをバックバッファに描画する
	DrawRectGraph(
		0, 0,
		static_cast<int>(m_position.x) - Game::kScreenWidth / 2,
		static_cast<int>(m_position.y) - Game::kScreenHeight / 2,
		Game::kScreenWidth,
		Game::kScreenHeight,
		m_worldScreen, FALSE
	);

}

void Camera::End() 
{

	//作成したワールドスクリーンの削除
	DeleteGraph(m_worldScreen);

}
