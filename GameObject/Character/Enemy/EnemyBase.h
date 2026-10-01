#pragma once
#include"../GameObject/Character/CharacterBase.h"

#include"../GameObject/Character/Enemy/EnemyData.h"

/// <summary>
/// “G‚Ì‹K’èƒNƒ‰ƒX
/// </summary>
class EnemyBase :public CharacterBase
{

public:

	EnemyBase();
	virtual ~EnemyBase()override = default;

	/// <summary>
	/// “G‚Ìƒf[ƒ^‚ğæ“¾
	/// </summary>
	/// <returns></returns>
	const EnemyData& GetEnemyData()const { return m_data; }

protected:

	EnemyData m_data;

};
