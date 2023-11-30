#pragma once
class ColorMe {
private:
	unsigned int color;

public:
	ColorMe();
	~ColorMe();

	void SwitchColor();

	void SetColor(unsigned int color);
	unsigned int GetColor();
};

