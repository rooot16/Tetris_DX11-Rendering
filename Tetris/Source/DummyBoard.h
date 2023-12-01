#pragma once
#include "Tile.h"

class DummyBoard {
public:
	Tile tile1;
	Tile tile2;
	Tile tile3;

	DummyBoard();
	~DummyBoard();

	void ChangeTile1Color(float r, float g, float b);
};