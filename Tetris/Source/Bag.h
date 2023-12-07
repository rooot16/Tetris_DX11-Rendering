#pragma once
#include <iostream>

class Bag {
private:
	int pieceBag[14];
	int pieceIndex;

	void ShuffleBag();

public:
	Bag();
	~Bag();

	int PullPiece();
	int GetNextPiece();

	std::string* GetPieces();
};

