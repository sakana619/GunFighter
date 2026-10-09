#include "NormalBullet.h"

namespace {

	constexpr float DEFAULT_DRAW_SCALE = 3.0f;

	//最大のアクティブ時間
	constexpr float MAX_ACTIVE_DURATION = 5.0f;
	//ヒットアニメーションのID
	constexpr int HIT_ANIMATION_ID = static_cast<int>(Animation::BulletAnimation::Hit);

}

NormalBullet::NormalBullet()
{
}

void NormalBullet::Update(float deltaTime)
{

	if (!m_animController->GetIsPlaying())m_isActive = false;

	m_animController->Update(deltaTime);

	if (m_isHit)return;

	float speed = m_data.speed * deltaTime;

	m_transform.position.x += cosf(m_moveAngleRad) * speed;
	m_transform.position.y += sinf(m_moveAngleRad) * speed;

	for (const auto& collision : m_collisions) {
		collision.shape->SetCenterPos(m_transform.position);
	}

	//経過時間を加算
	m_elapsedTimeSec += deltaTime;
	//アクティブの最大時間を超えていたら
	if (m_elapsedTimeSec > MAX_ACTIVE_DURATION && !IsPlayingHitAnim()) {
		m_animController->PlayAnimation(static_cast<int>(Animation::BulletAnimation::Hit));
	}


}

void NormalBullet::Draw()
{

	//ヒットの場合真っ直ぐ表示する、そうでないなら角度を合わせる
	float angle = IsPlayingHitAnim() ? 0.0f : m_moveAngleRad;

	m_animController->Draw(DEFAULT_DRAW_SCALE * m_data.scale, angle);

	for (const auto& collision : m_collisions) {
		collision.shape->DrawCollisionShape();
	}

}

void NormalBullet::End()
{
}

bool NormalBullet::IsPlayingHitAnim() const
{
	//現在の再生中のアニメーションIDとヒットアニメーションのIDが一致していればtrue
	return m_animController->GetPlayingAnimIndex() == HIT_ANIMATION_ID;
}
