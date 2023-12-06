#pragma once
#include "Tile.h"
#include "Piece.h"
#include "Bag.h"
#include "GameConfig.h"
#include "Score.h"

class Board {
	std::shared_ptr<GameConfig> gameConfig;
private:
	Tile** tiles;
	int rows;
	int columns;
	int size;

	Bag bag;

	Piece piece;
	Piece heldPiece;
	float fallSpeed;

	GW::AUDIO::GAudio audioEngine;
	GW::AUDIO::GSound move;
	GW::AUDIO::GSound collide;

	void Update();

public:

	Board(int sizeX, int sizeY);
	~Board();

	Score score;
	Tile& GetTile(int row, int column);
	Tile& GetTile(int index);  

	bool MovePieceUp(bool checkOnly = false);
	bool MovePieceDown(bool checkOnly = false);
	bool MovePieceLeft(bool checkOnly = false);
	bool MovePieceRight(bool checkOnly = false);

	void RotatePieceClockwise();
	void RotatePieceCounterClockwise();

	void ClearLines();
	void PlacePiece();

	void HoldPiece();

	void Board::SetTileColor(int index, GW::MATH2D::GVECTOR3F color);
	void Board::SetTileColor(int row, int column, GW::MATH2D::GVECTOR3F color);

	void SetTileState(int index, bool state);
	void SetTileState(int row, int column, bool state);

	int GetRowCount();
	int GetColumnCount();

	std::string GetHeldPieceType();

	void SetColumnColor();

	void CollideAudio();
};
