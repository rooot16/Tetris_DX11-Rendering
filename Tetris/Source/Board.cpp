#include "Board.h"
#include "Application.h"

void Board::Update() {
	//set inactive tiles
	for (int y = 0; y < rows; y++)
		for (int x = 0; x < columns; x++)
			if (!tiles[y][x].GetState())
				tiles[y][x].SetColor({ 0,0,0 });

	//render piece here
	//include offsets later
	tiles[piece.GetY()][piece.GetX()].SetColor(piece.GetColor());
	MoveAudio();
}

void Board::PlacePiece() {
	//include offsets later
	tiles[piece.GetY()][piece.GetX()].SetColor(piece.GetColor());
	tiles[piece.GetY()][piece.GetX()].SetState(true);
	//create new piece and remove old one
	piece = Piece(1);
	//plays collide sound
	CollideAudio();
}

Board::Board(int rows, int columns) : rows(rows), columns(columns) {

	tiles = new Tile * [rows];
	for (int i = 0; i < rows; ++i)
		tiles[i] = new Tile[columns];

	for (int y = 0; y < columns; y++)
		for (int x = 0; x < rows; x++)
			tiles[x][y].SetCords(x, y);

	size = rows * columns;
	fallSpeed = 1.0f;

	piece = Piece(1);

	//audio initialization
	audioEngine.Create();
	collide.Create("../SoundFX/Collide.wav", audioEngine, .075f);
	move.Create("../SoundFX/movePling.wav", audioEngine, .075f);

	Update();

}

Board::~Board() {

	for (int i = 0; i < rows; ++i)
		delete[] tiles[i];

	delete[] tiles;
}

Tile& Board::GetTile(int row, int column) {
	return tiles[column][row];
}

Tile& Board::GetTile(int index) {
	return tiles[0][index];
}

void Board::MovePieceUp() {

	if (piece.GetY() > 0) {
		piece.SetY(piece.GetY() - 1);
		Update();
	}
	else
		CollideAudio();
}

void Board::MovePieceDown() {

	if (piece.GetY() < rows - 1) {
		piece.SetY(piece.GetY() + 1);
		Update();
	}
	else
		CollideAudio();
}

void Board::MovePieceLeft() {

	if (piece.GetX() > 0) {
		piece.SetX(piece.GetX() - 1);
		Update();
	}
	else
		CollideAudio();
}

void Board::MovePieceRight() {

	if (piece.GetX() < columns - 1) {
		piece.SetX(piece.GetX() + 1);
		Update();
	}
	else
		CollideAudio();
}

void Board::SetTileColor(int index, GW::MATH2D::GVECTOR3F color) {
	GetTile(index).SetColor(color);
}

void Board::SetTileColor(int row, int column, GW::MATH2D::GVECTOR3F color) {
	GetTile(row, column).SetColor(color);
}

void Board::SetTileState(int index, bool state) {
	GetTile(index).SetState(state);
}

void Board::SetTileState(int row, int column, bool state) {
	GetTile(row, column).SetState(state);
}

void Board::SetColumnColor() {
	for (int i = 0; i < rows; i++) {
		GetTile(5, i).SetColor({ 1,1,1 });
	}
}

void Board::MoveAudio() {
	move.Play();
}
void Board::CollideAudio(){
	collide.Play();
}


