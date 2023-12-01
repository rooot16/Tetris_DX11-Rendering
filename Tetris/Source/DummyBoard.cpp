#include "DummyBoard.h"

DummyBoard::DummyBoard() {
	tile1.SetColor(0.67, 0.32, 0.99);
	tile2.SetColor(0.24, 0.72, 0.54);
	tile3.SetColor(0.33, 0.44, 0.55);
}

DummyBoard::~DummyBoard() {
}

void DummyBoard::ChangeTile1Color(float r, float g, float b) {
	tile1.SetColor(r, g, b);
}
