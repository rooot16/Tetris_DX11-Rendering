#pragma once
class ColorMe {
public:
	unsigned int R;
	unsigned int B;
	unsigned int G;
	unsigned int A;

	ColorMe();
	~ColorMe();

	void SwitchColor();

	void SetColor(unsigned int R, unsigned int G, unsigned int B, unsigned int A);
	unsigned int GetR();
	unsigned int GetG();
	unsigned int GetB();
	unsigned int GetA();
};

