#include "Tile.h"

Tile::Tile() : x(0), y(0) {
	state = false;
	curColor.r = 0;
	curColor.g = 0;
	curColor.b = 0;
}

Tile::Tile(int x, int y) : x(x), y(y) {
	state = false;
	curColor.r = 0;
	curColor.g = 0;
	curColor.b = 0;
}

Tile::~Tile() {
}

void Tile::SetState(bool state) {
	this->state = state;
}

bool Tile::GetState() {
	return state;
}

void Tile::SetColor(float r, float g, float b) {
	this->curColor.r = r;
	this->curColor.g = g;
	this->curColor.b = b;
}

void Tile::SetCords(int x, int y) {
	this->x = x;
	this->y = y;
}

Tile::Color Tile::GetColor() {
	return curColor;
}
