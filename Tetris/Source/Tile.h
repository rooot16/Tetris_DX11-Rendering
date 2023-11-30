#pragma once
class Tile {
private:
	bool state;
	unsigned int curColor;
	int x;
	int y;

public:
	Tile();
	Tile(int x, int y);
	~Tile();

	void SetState(bool state);
	void SetColor(unsigned int color);
	void SetCords(int x, int y);

	bool GetState();
	unsigned int GetColor();
};

