#pragma once
#include "Tile.h"
#include "Piece.h"

class Board {
private:
	Tile** tiles;
	int rows;
	int columns;
	int size;

	Piece piece;
	float fallSpeed;

	void Update();
	void PlacePiece();

public:
	Board(int sizeX, int sizeY);
	~Board();

	Tile& GetTile(int row, int column);
	Tile& GetTile(int index);

	void MovePieceDown();
	void MovePieceLeft();
	void MovePieceRight();

	void Board::SetTileColor(int index, float r, float g, float b);
	void Board::SetTileColor(int row, int column, float r, float g, float b);

	void SetTileState(int index, bool state);
	void SetTileState(int row, int column, bool state);
};
