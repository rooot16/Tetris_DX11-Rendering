#pragma once
class Tile {
private:
	bool state;
	GW::MATH2D::GVECTOR3F curColor;
	int x;
	int y;

public:
	Tile();
	Tile(int x, int y);
	~Tile();

	void SetState(bool state);
	void SetColor(GW::MATH2D::GVECTOR3F color);
	void SetCords(int x, int y);

	bool GetState();
	GW::MATH2D::GVECTOR3F GetColor();
};

