#pragma once

class Piece {
private:

	enum Type { O, T, I, L, J, S, Z, Default };
	Type type;

	int x;
	int y;

	int rotation;

	GW::MATH2D::GVECTOR3F color;


public:

	int offsetsX[4];
	int offsetsY[4];

	Piece(int type);
	Piece();
	~Piece();

	void RotateClockwise();
	void RotateCounterClockwise();

	void SetX(const int x);
	void SetY(const int y);

	int GetX();
	int GetY();

	bool IsO();

	GW::MATH2D::GVECTOR3F GetColor();
};
