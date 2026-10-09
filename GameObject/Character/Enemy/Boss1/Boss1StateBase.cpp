#include "Boss1StateBase.h"

#include<string>
#include<cassert>

std::vector<int> Boss1StateBase::m_moveEffect;

namespace {

	//移動エフェクトのファイルパス
	const char* const MOVE_EFFECT_PATH = ".\\Resource\\Enemy\\TeleportAttack\\force-field";
	//移動エフェクトのアニメーションの数
	constexpr int MOVE_EFFECT_ANIM_COUNT = 5;

}

Boss1StateBase::Boss1StateBase(EnemyBoss1& owner, Boss1StateMachine& stateMachine) :
	m_owner(owner),
	m_stateMachine(stateMachine),
	m_elapsedTimeSec(0.0f),
	m_effectMotionCounter(0.0f),
	m_effectMotionFrame(0)
{
	//読み込まれていなければ画像を読み込む
	if (!m_moveEffect.empty())return;

	m_moveEffect.reserve(MOVE_EFFECT_ANIM_COUNT);

	for (int i = 0; i < MOVE_EFFECT_ANIM_COUNT; i++) {
		//ファイルパスの作成
		std::string filePath = MOVE_EFFECT_PATH + std::to_string(i + 1) + ".png";
		//画像の読み込み
		int graph = LoadGraph(filePath.c_str());
		//失敗していたら警告
		assert(graph != -1 && "敵の移動演出読み込み失敗");
		//画像の追加
		m_moveEffect.push_back(graph);

	}

}

void Boss1StateBase::UpdateMoveEffect(float deltaTime)
{

	m_effectMotionCounter += deltaTime;

	if (m_effectMotionCounter < 0.1f)return;

	m_effectMotionCounter = 0;

	m_effectMotionFrame++;

	if (m_effectMotionFrame >= m_moveEffect.size() - 1) {
		m_effectMotionFrame = 0;
	}

}
