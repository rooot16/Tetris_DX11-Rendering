#include "Tile.h"

Tile::Tile() {
	state = false;
	color = 0x00000000;
}

Tile::~Tile() {
}

void Tile::SetState(bool state) {
	this->state = state;
}

bool Tile::GetState() {
	return state;
}

void Tile::SetColor(unsigned int color) {
	this->color = color;
}

unsigned int Tile::GetColor() {
	return color;
}
