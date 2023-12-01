#include "Tile.h"

Tile::Tile() : x(0), y(0) {
	state = false;
	curColor = { 0,0,0 };
}

Tile::Tile(int x, int y) : x(x), y(y) {
	state = false;
	curColor = { 0,0,0 };
}

Tile::~Tile() {
}

void Tile::SetState(bool state) {
	this->state = state; 
}

bool Tile::GetState() {
	return state;
}

void Tile::SetColor(GW::MATH2D::GVECTOR3F color) {
	this->curColor = color;
}

void Tile::SetCords(int x, int y) {
	this->x = x;
	this->y = y;
}

GW::MATH2D::GVECTOR3F Tile::GetColor() {
	return curColor;
}
