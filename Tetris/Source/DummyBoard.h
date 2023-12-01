#pragma once
#include "Tile.h"

class DummyBoard {
public:
	Tile tile1;
	Tile tile2;
	Tile tile3;

	DummyBoard();
	~DummyBoard();

	void DummyBoard::ChangeTile1Color(GW::MATH2D::GVECTOR3F color);
};