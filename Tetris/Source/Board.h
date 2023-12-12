#pragma once
#include "Tile.h"
#include "Piece.h"
#include "Bag.h"
#include "Score.h"

class Board {
private:
	Tile** tiles;
	int rows;
	int columns;
	int size;

	float gravity;
	int level;
	int totalLinesCleared;

	bool gameLost;

	bool timerStarted;
	int piecePlaceDelay;
	std::chrono::time_point<std::chrono::steady_clock> startTime;
	std::chrono::time_point<std::chrono::steady_clock> endTime;

	Bag bag;

	Piece curPiece;
	Piece heldPiece;
	Piece nextPiece;
	float fallSpeed;

	GW::AUDIO::GAudio audioEngine;
	GW::AUDIO::GSound move;
	GW::AUDIO::GSound collide;
	GW::AUDIO::GSound rotate;
	GW::AUDIO::GSound clear;
	GW::AUDIO::GSound bagging;
	GW::AUDIO::GSound lose;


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

	void TryPlacePiece();
	void PlacePiece();
	void HardDrop();

	void HoldPiece();

	void Board::SetTileColor(int index, GW::MATH2D::GVECTOR3F color);
	void Board::SetTileColor(int row, int column, GW::MATH2D::GVECTOR3F color);

	void SetTileState(int index, bool state);
	void SetTileState(int row, int column, bool state);
	void SetGravity(float speed);

	int GetRowCount();
	int GetColumnCount();
	float GetGravity();
	bool GetGameLost();
	int GetLevel();

	std::string GetHeldPieceType();
	std::string* GetBagPieces();

	void SetColumnColor();
};
