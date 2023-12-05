#include "Board.h"
#include "Application.h"

void Board::Update() {
	
	for (int row = 0; row < rows; row++)
		for (int column = 0; column < columns; column++)
			if (!tiles[row][column].GetState())
				tiles[row][column].SetColor({ 0,0,0 });

	for (int column = 0; column < columns; column++) 
		tiles[5][column].SetColor({ 0.3, 0.3, 0.3 });

	for (int i = 0; i < 4; i++) {
		int newX = piece.GetX() + piece.offsetsX[i];
		int newY = piece.GetY() + piece.offsetsY[i];

		if (newX >= 0 && newX < columns && newY >= 0 && newY < rows) 
			tiles[newY][newX].SetColor(piece.GetColor());
	}

	move.Play();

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

	piece = Piece(bag.PullPiece());
	heldPiece = Piece(7);

	//audio initialization
	audioEngine.Create();
	collide.Create("../SoundFX/Collide.wav", audioEngine, .075f);
	move.Create("../SoundFX/movePling.wav", audioEngine, .075f);

	/*std::shared_ptr<const GameConfig> readCfg = _gameConfig.lock();
	x = (*readCfg).at("Board").at("col").as<int>();
	y = (*readCfg).at("Board").at("row").as<int>();*/


	Update();

}

Board::~Board() {

	for (int i = 0; i < rows; ++i)
		delete[] tiles[i];

	delete[] tiles;

	piece.~Piece();
}

Tile& Board::GetTile(int row, int column) {
	return tiles[column][row];
}

Tile& Board::GetTile(int index) {
	return tiles[0][index];
}

bool Board::MovePieceUp(bool checkOnly) {
	bool moveable = true;

	for (int i = 0; i < 4; i++)
		if (!((piece.GetY() + piece.offsetsY[i]) > 0 && !tiles[piece.GetY() + piece.offsetsY[i] - 1][piece.GetX() + piece.offsetsX[i]].GetState()))
			moveable = false;


	if (moveable && !checkOnly) {
		piece.SetY(piece.GetY() - 1);
		Update();
	}
	else
		CollideAudio();

	return moveable;
}

bool Board::MovePieceDown(bool checkOnly) {
	bool moveable = true;

	for (int i = 0; i < 4; i++)
		if (!((piece.GetY() + piece.offsetsY[i]) < rows - 1 && !tiles[piece.GetY() + piece.offsetsY[i] + 1][piece.GetX() + piece.offsetsX[i]].GetState()))
			moveable = false;

	if (moveable && !checkOnly) {
		piece.SetY(piece.GetY() + 1);
		Update();
	}
	else {
		CollideAudio();
		//PlacePiece();
	}

	return moveable;
}

bool Board::MovePieceLeft(bool checkOnly) {

	bool moveable = true;
	for (int i = 0; i < 4; i++) {
		int newX = piece.GetX() + piece.offsetsX[i] - 1;
		int newY = piece.GetY() + piece.offsetsY[i];

		if (newX >= 0 && newX < columns - 1 && newY >= 0 && newY < rows - 1) {
			if (tiles[newY][newX].GetState())
				moveable = false;
		}
		else if (newX < 0 || newX > columns - 1)
			moveable = false;

	}

	if (moveable && !checkOnly) {
		piece.SetX(piece.GetX() - 1);
		Update();
	}
	else
		CollideAudio();

	return moveable;
}

bool Board::MovePieceRight(bool checkOnly) {

	bool moveable = true;
	for (int i = 0; i < 4; i++) {
		int newX = piece.GetX() + piece.offsetsX[i] + 1;
		int newY = piece.GetY() + piece.offsetsY[i];

		if (newX >= 0 && newX < columns - 1 && newY >= 0 && newY < rows - 1) {
			if (tiles[newY][newX].GetState())
				moveable = false;
		}
		else if (newX < 0 || newX > columns - 1)
			moveable = false;

	}

	if (moveable && !checkOnly) {
		piece.SetX(piece.GetX() + 1);
		Update();
	}
	else
		CollideAudio();

	return moveable;
}

//TODO: Wall kicks and Floor kicks
void Board::RotatePieceClockwise() {

	if (piece.IsO())
		return;

	Piece copyPiece = piece;

	for (int i = 0; i < 4; i++) {
		piece.offsetsX[i] = piece.offsetsY[i];
		piece.offsetsX[i] *= -1;

		piece.offsetsY[i] = copyPiece.offsetsX[i];
	}

	bool needsWallKick = false;
	for (int i = 0; i < 4; i++) {
		int newX = piece.GetX() + piece.offsetsX[i];
		int newY = piece.GetY() + piece.offsetsY[i];

		if (newX >= 0 && newX < columns - 1 && newY >= 0 && newY < rows - 1) {
			if (tiles[newY][newX].GetState())
				needsWallKick = true;
		}
		else if (newX < 0 || newX > columns - 1)
			needsWallKick = true;
	}

	if (needsWallKick && MovePieceRight(true))
		if (MovePieceRight())
			needsWallKick = false;

	if (needsWallKick && MovePieceLeft(true))
		if (MovePieceLeft())
			needsWallKick = false;

	//floor kick check
	/*if (needsWallKick && MovePieceUp(true))
		if (piece.CanFloorKick() && MovePieceUp()) {
			piece.FloorKicked();
			needsWallKick = false;
		}*/

	if (needsWallKick)
		piece = copyPiece;

	Update();

}

void Board::RotatePieceCounterClockwise() {

	if (piece.IsO())
		return;

	Piece copyPiece = piece;

	for (int i = 0; i < 4; i++) {
		piece.offsetsY[i] = piece.offsetsX[i];
		piece.offsetsY[i] *= -1;

		piece.offsetsX[i] = copyPiece.offsetsY[i];
	}

	bool needsWallKick = false;
	for (int i = 0; i < 4; i++) {
		int newX = piece.GetX() + piece.offsetsX[i];
		int newY = piece.GetY() + piece.offsetsY[i];

		if (newX >= 0 && newX < columns - 1 && newY >= 0 && newY < rows - 1) {
			if (tiles[newY][newX].GetState())
				needsWallKick = true;
		}
		else if (newX < 0 || newX > columns - 1)
			needsWallKick = true;
	}

	if (needsWallKick && MovePieceRight(true))
		if (MovePieceRight())
			needsWallKick = false;

	if (needsWallKick && MovePieceLeft(true))
		if (MovePieceLeft())
			needsWallKick = false;

	//floor kick check
	/*if (needsWallKick && MovePieceUp(true))
		if (piece.CanFloorKick() && MovePieceUp()) {
			piece.FloorKicked();
			needsWallKick = false;
		}*/

	if (needsWallKick)
		piece = copyPiece;

	Update();

}

void Board::PlacePiece() {

	for (int i = 0; i < 4; i++) {
		tiles[piece.GetY() + piece.offsetsY[i]][piece.GetX() + piece.offsetsX[i]].SetColor(piece.GetColor());
		tiles[piece.GetY() + piece.offsetsY[i]][piece.GetX() + piece.offsetsX[i]].SetState(true);
	}

	piece = Piece(bag.PullPiece());

	ClearLines();

	Update();
}

void Board::ClearLines() {
	int linesCleared = 0;

	for (int curRow = 0; curRow < rows; curRow++) {
		bool clear = true;

		for (int column = 0; column < columns; column++)
			if (!tiles[curRow][column].GetState())
				clear = false;

		if (clear) {
			linesCleared++;
			for (int column = 0; column < columns; column++)
				for (int rowsAbove = curRow; rowsAbove > 0; rowsAbove--) {
					tiles[rowsAbove][column].SetColor(tiles[rowsAbove - 1][column].GetColor());
					tiles[rowsAbove][column].SetState(tiles[rowsAbove - 1][column].GetState());
				}
		}
	}

	//TODO: score stuff here

	Update();
}

void Board::SetTileColor(int index, GW::MATH2D::GVECTOR3F color) {
	GetTile(index).SetColor(color);
}

void Board::SetTileColor(int row, int column, GW::MATH2D::GVECTOR3F color) {
	GetTile(row, column).SetColor(color);
}

void Board::HoldPiece() {
	if (heldPiece.type == Piece::Default) {
		heldPiece = piece;
		piece = Piece(bag.PullPiece());
	}
	else if (heldPiece.type != Piece::Default && piece.CanHold()) {
		piece.Held();
		std::swap(heldPiece, piece);
		piece.SetX(5);
		piece.SetY(5);
	}
	Update();
}

void Board::SetTileState(int index, bool state) {
	GetTile(index).SetState(state);
}

void Board::SetTileState(int row, int column, bool state) {
	GetTile(row, column).SetState(state);
}

int Board::GetRowCount() {
	return rows;
}

int Board::GetColumnCount() {
	return columns;
}

std::string Board::GetHeldPieceType() {
	switch (heldPiece.type) {
	case Piece::I:
		return "I";
	case Piece::J:
		return "J";
	case Piece::L:
		return "L";
	case Piece::O:
		return "O";
	case Piece::S:
		return "S";
	case Piece::T:
		return "T";
	case Piece::Z:
		return "Z";
	default:
		return "Default";
	}
}

//OBSOLETE DELETE WHEN DONE
void Board::SetColumnColor() {
	for (int i = 0; i < rows; i++) {
		GetTile(5, i).SetColor({ 1,1,1 });
		GetTile(5, i).SetState(true);
	}

	for (int i = 0; i < columns; i++) {
		GetTile(i, 5).SetColor({ 1,1,1 });
		GetTile(i, 5).SetState(true);
	}
}

void Board::CollideAudio() {
	collide.Play();
}



