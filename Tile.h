#pragma once
class Tile {
private:
	bool state;
	unsigned int color;

public:
	Tile();
	~Tile();

	void SetState(bool state);
	void SetColor(unsigned int color);

	bool GetState();
	unsigned int GetColor();
};

