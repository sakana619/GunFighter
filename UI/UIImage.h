#pragma once
#include"../UI/UIBase.h"

class UIImage :public UIBase
{

public:

	UIImage();
	UIImage(int graphHandle);
	virtual ~UIImage()override = default;

	virtual void Init();
	virtual void Update(float deltaTime);
	virtual void Draw();
	virtual void End();

protected:

};
