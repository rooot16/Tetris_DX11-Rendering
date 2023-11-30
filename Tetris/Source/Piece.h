#pragma once

class Piece {
private:
	enum Type { O, T, I, L, J, S, Z };

	Type type;
	int x;
	int y;
	int* offsets[3];
	int rotation;

	unsigned int color;


public:
	Piece(int type);
	Piece();
	~Piece();

	void Rotate();

	void SetX(const int x);
	void SetY(const int y);

	int GetX();
	int GetY();

	unsigned int GetColor();
};
