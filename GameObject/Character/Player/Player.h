#pragma once
#include"../GameObject/Character/CharacterBase.h"

class Player :public CharacterBase
{

public:

	Player();
	~Player()override = 0;

	void Init()override;
	void Update(float deltaTime)override;
	void Draw()override;
	void End()override;

	/// <summary>
	/// Õ“ËŒ‹‰Ê‚Ì‰ğŒˆ‚ğs‚¤
	/// </summary>
	/// <param name="result"></param>
	/// <param name="myData"></param>
	/// <param name="otherData"></param>
	/// <param name="other"></param>
	void ResolveCollision(
		const Collision::Result result,
		const CollisionData& myData,
		const CollisionData& otherData,
		CollisionTag other)override;


private:



};
