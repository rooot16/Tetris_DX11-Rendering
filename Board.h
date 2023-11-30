#pragma once
#include "Tile.h"

class Board {
private:
	Tile** tiles;
	int rows;
	int columns;
	int size;

public:
	Board(int sizeX, int sizeY);
	~Board();

	Tile& GetTile(int row, int column);
	Tile& GetTile(int index);

	void SetTileColor(int index, unsigned int color);
	void SetTileColor(int row, int column, unsigned int color);

	void SetTileState(int index, bool state);
	void SetTileState(int row, int column, bool state);
};
