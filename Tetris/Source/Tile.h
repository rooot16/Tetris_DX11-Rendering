#pragma once
class Tile {
private:
	struct Color {
		float r;
		float g;
		float b;
	};

	bool state;
	Color curColor;
	int x;
	int y;

public:
	Tile();
	Tile(int x, int y);
	~Tile();

	void SetState(bool state);
	void SetColor(float r, float g, float b);
	void SetCords(int x, int y);

	bool GetState();
	Color GetColor();
};

