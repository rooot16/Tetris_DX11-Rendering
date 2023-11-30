#include "Board.h"

Board::Board(int rows, int columns) : rows(rows), columns(columns) {

	tiles = new Tile * [rows];
	for (int i = 0; i < rows; ++i)
		tiles[i] = new Tile[columns];

	size = rows * columns;
}

Board::~Board() {

	for (int i = 0; i < rows; ++i)
		delete[] tiles[i];

	delete[] tiles;
}

Tile& Board::GetTile(int row, int column) {
	return tiles[row][column];
}

Tile& Board::GetTile(int index) {
	return tiles[0][index];
}

void Board::SetTileColor(int index, unsigned int color) {
	GetTile(index).SetColor(color);
}

void Board::SetTileColor(int row, int column, unsigned int color) {
	GetTile(row, column).SetColor(color);
}

void Board::SetTileState(int index, bool state) {
	GetTile(index).SetState(state);
}

void Board::SetTileState(int row, int column, bool state) {
	GetTile(row, column).SetState(state);
}

