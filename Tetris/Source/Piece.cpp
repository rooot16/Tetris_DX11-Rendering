#include "Piece.h"

Piece::Piece(int type) {

	rotation = 0;
	x = 0;
	y = 0;

	offsets[0] = 0;
	offsets[1] = 0;
	offsets[2] = 0;

	this->type = (Type)type;
	color = 0xFFFFFFFF;

}

Piece::Piece() {
	rotation = 0;
	x = 0;
	y = 0;

	offsets[0] = 0;
	offsets[1] = 0;
	offsets[2] = 0;

	this->type = (Type)1;
	color = 0xFFFFFFFF;
}

Piece::~Piece() {
}

void Piece::Rotate() {

	rotation++;

	if (rotation > 3)
		rotation = 0;
}

void Piece::SetX(const int x) {
	this->x = x;
}

void Piece::SetY(const int y) {
	this->y = y;
}

int Piece::GetX() {
	return x;
}

int Piece::GetY() {
	return y;
}

unsigned int Piece::GetColor() {
	return color;
}
