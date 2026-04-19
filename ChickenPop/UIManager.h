#pragma once
class UIManager
{
	DECLARE_SINGLE(UIManager);
public:
	void Init();
	void Update();
	void Render(HDC _hdc);
};

