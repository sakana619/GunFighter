#include "Boss1StateDeath.h"
#include"../GameObject/Character/Enemy/Boss1/EnemyBoss1.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateBase.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateMachine.h"

#include<DxLib.h>
#include<string>
#include<cassert>
#include"../GameObject/GameObject.h"
#include"../System/SoundManager.h"

namespace {
	//死亡演出のファイルパス
	const char* const DEATH_EFFECT_ANIM_PATH = ".\\Resource\\Enemy\\Boss1\\Death\\big-explosion";
	//死亡演出のアニメーションの数
	constexpr int MOVE_EFFECT_ANIM_COUNT = 9;
	//死亡アニメーションのフレームを変える時間
	constexpr float CHANGE_FRAME_EFFECT_SEC = 0.2f;
	//死亡アニメーションの拡大率
	constexpr float DEATH_EFFECT_SCALE = 3.0f;

}

Boss1StateDeath::Boss1StateDeath(EnemyBoss1& owner, Boss1StateMachine& stateMachine, std::function<void()> finishDeathEffect) :
	Boss1StateBase(owner, stateMachine),
	m_effect(),
	m_effectMotionCounter(0),
	m_effectMotionFrame(0),
	m_finishDeathEffect(finishDeathEffect)
{

	m_effect.reserve(MOVE_EFFECT_ANIM_COUNT);

	for (int i = 0; i < MOVE_EFFECT_ANIM_COUNT; i++) {
		//ファイルパスの作成
		std::string filePath = DEATH_EFFECT_ANIM_PATH + std::to_string(i + 1) + ".png";
		//画像の読み込み
		int graph = LoadGraph(filePath.c_str());
		//失敗していたら警告
		assert(graph != -1 && "敵の死亡演出読み込み失敗");
		//画像の追加
		m_effect.push_back(graph);

	}

}

void Boss1StateDeath::Update(float deltaTime)
{
	//アニメーション再生中なら処理しない
	if (m_owner.IsPlayingAnimation()) return;

	m_effectMotionCounter += deltaTime;

	//切り替えのタイミングになっていたら
	if (m_effectMotionCounter > CHANGE_FRAME_EFFECT_SEC) {
		//カウンターのリセット
		m_effectMotionCounter = 0;

		//アニメーションがあるか判定
		bool isExistAnimation = m_effectMotionFrame < m_effect.size() - 1;

		if (isExistAnimation) {
			//アニメーションのフレーム更新
			m_effectMotionFrame++;
		}
		else {
			//死亡エフェクト終了イベント実行
			m_finishDeathEffect();
		}

	}

}

void Boss1StateDeath::OnDraw()
{

	Vector3 ownerPos = m_owner.GetPosition();
	//使用者の座標に死亡エフェクトの表示
	DrawRotaGraph(ownerPos.x, ownerPos.y, DEATH_EFFECT_SCALE, 0.0f, m_effect[m_effectMotionFrame], TRUE);

}

void Boss1StateDeath::Setup()
{
	//死亡アニメーションの再生
	m_owner.PlayAnimation(Animation::Boss1Animation::Death);
	//死亡演出のリセット
	m_effectMotionCounter = 0;
	m_effectMotionFrame = 0;
	//SEの再生
	SoundManager::GetInstance().PlaySe(Sound::SE::EnemyDeath);
}

void Boss1StateDeath::Teardown()
{
}
