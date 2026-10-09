#pragma once
#include"../UI/Menu/UIMenu.h"

class UIMessage;

class TitleMenu :public UIMenu
{

public:

	TitleMenu();
	~TitleMenu() = default;

	void Init()override;

private:

	UIMessage* m_startMessage;

	UIMessage* m_endMessage;

};
