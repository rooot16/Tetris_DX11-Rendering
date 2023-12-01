#include "DummyBoard.h"

DummyBoard::DummyBoard() {
	tile1.SetColor(GW::MATH2D::GVECTOR3F{ 0.67, 0.32, 0.99 });
	tile2.SetColor(GW::MATH2D::GVECTOR3F{ 0.24, 0.72, 0.54 });
	tile3.SetColor(GW::MATH2D::GVECTOR3F{ 0.33, 0.44, 0.55 });
}

DummyBoard::~DummyBoard() {
}

void DummyBoard::ChangeTile1Color(GW::MATH2D::GVECTOR3F color) {
	tile1.SetColor(color);
}
