#include "Board.h"
#include "Application.h"

void Board::Update() {
	//set inactive tiles
	for (int y = 0; y < rows; y++)
		for (int x = 0; x < columns; x++)
			if (tiles[x][y].GetState() == false)
				tiles[x][y].SetColor({0,0,0});

	//render piece here
	//include offsets later
	tiles[piece.GetX()][piece.GetY()].SetColor(piece.GetColor());
}

void Board::PlacePiece() {
	//include offsets later
	tiles[piece.GetX()][piece.GetY()].SetColor(piece.GetColor());
	tiles[piece.GetX()][piece.GetY()].SetState(true);
	//create new piece and remove old one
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

void Board::MovePieceUp()
{
	if (GetAsyncKeyState('W'))
	{
		piece.SetY(piece.GetY() - 1);
		Update();
	}
}

void Board::MovePieceDown() {
	//piece.SetY(piece.GetY() - 1);
	//Update();
	if (GetAsyncKeyState('S'))
	{
		piece.SetY(piece.GetY() - 1);
		Update();
	}
}

void Board::MovePieceLeft() {
	//piece.SetX(piece.GetX() - 1);
	//Update();
	if (GetAsyncKeyState('A'))
	{
		piece.SetX(piece.GetX() - 1);
		Update();
	}
}

void Board::MovePieceRight() {
	//piece.SetX(piece.GetX() + 1);
	//Update();
	if (GetAsyncKeyState('D'))
	{
		piece.SetX(piece.GetX() + 1);
		Update();
	}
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

void Board::playAudio()
{
	GW::AUDIO::GAudio audioEngine;
	audioEngine.Create();
	GW::AUDIO::GSound move;
	move.Create("../SoundFX/movePling.wav", audioEngine, 1);
	move.Play();
}


