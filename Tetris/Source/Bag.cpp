#include "Bag.h"

Bag::Bag() : pieceIndex(0) {

	for (int i = 0; i < 7; i++) {
		pieceBag[i] = i;
		pieceBag[i + 7] = i;
	}

	std::srand((unsigned)(std::time(nullptr)));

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
	for (int i = 13; i > 0; i--) {
		int j = std::rand() % (i + 1);
		std::swap(pieceBag[i], pieceBag[j]);
	}

	pieceIndex = 0;
}
