#pragma once

class Piece {
private:
	enum Type { O, T, I, L, J, S, Z };

	Type type;
	int x;
	int y;
	int* offsets[3];
	int rotation;

	GW::MATH2D::GVECTOR3F color;


public:
	Piece(int type);
	Piece();
	~Piece();

	void Rotate();

	void SetX(const int x);
	void SetY(const int y);

	int GetX();
	int GetY();

	GW::MATH2D::GVECTOR3F GetColor();
};
