#include "Bag.h"

Bag::Bag() : pieceIndex(0) {

	std::srand((unsigned)(std::time(nullptr)));

	for (int i = 0; i < 7; i++) 
		pieceBag[i] = i;
	
	for (int i = 0; i < 7; i++) {
		int j = std::rand() % (i + 1);
		std::swap(pieceBag[i], pieceBag[j]);
	}

	for (int i = 7; i < 14; i++) 
		pieceBag[i] = i - 7;
	
	ShuffleBag();

}

Bag::~Bag() {

}

int Bag::PullPiece() {

	int piece = pieceBag[pieceIndex];
	pieceIndex++;

	if (pieceIndex >= 7) {

		for (int i = 0; i < 7; i++) {
			pieceBag[i] = i;
			pieceBag[i + 7] = i;
		}

		ShuffleBag();
	}

	return piece;
}

//Fisher-Yates algorithm
void Bag::ShuffleBag() {

	for (int i = 13; i > 7; i--) {
		int j = 7 + std::rand() % (i - 7 + 1);
		std::swap(pieceBag[i], pieceBag[j]);
	}

	pieceIndex = 0;
}
