#include "Board.h"
#include "Application.h"
#include "UIs/UIRenderer.h"

void Board::Update() {

	for (int row = 0; row < rows; row++)
		for (int column = 0; column < columns; column++)
			if (!tiles[row][column].GetState())
				tiles[row][column].SetColor({ 0,0,0 });

	for (int column = 0; column < columns; column++)
		if (!tiles[5][column].GetState())
			tiles[5][column].SetColor({ 0.3, 0.3, 0.3 });

	for (int i = 0; i < 4; i++) {
		int newX = nextPiece.GetX() + nextPiece.offsetsX[i];
		int newY = nextPiece.GetY() + nextPiece.offsetsY[i];

		if (!tiles[newY][newX].GetState())
			tiles[newY][newX].SetColor({ 0.3, 0.3, 0.3 });
		else {
			gameLost = true;
			lose.Play();
		}
	}

	//Highlight drop zone
	int fallHeight = rows + 1;
	for (int i = 0; i < 4; i++) {
		int offset = 0;

		while ((curPiece.GetY() + curPiece.offsetsY[i] + offset) < rows - 1) {
			if (tiles[curPiece.GetY() + curPiece.offsetsY[i] + offset + 1][curPiece.GetX() + curPiece.offsetsX[i]].GetState()) {
				break;
			}
			offset++;
		}

		if (offset < fallHeight)
			fallHeight = offset;
	}
	for (int i = 0; i < 4; i++) {
		int newX = curPiece.GetX() + curPiece.offsetsX[i];
		int newY = curPiece.GetY() + curPiece.offsetsY[i] + fallHeight;
		tiles[newY][newX].SetColor({ 0.3, 0.3, 0.3 });
	}

	for (int i = 0; i < 4; i++) {
		int newX = curPiece.GetX() + curPiece.offsetsX[i];
		int newY = curPiece.GetY() + curPiece.offsetsY[i];

		if (newX >= 0 && newX < columns && newY >= 0 && newY < rows)
			tiles[newY][newX].SetColor(curPiece.GetColor());
	}

	move.Play();

}

Board::Board(int rows, int columns) : rows(rows), columns(columns), piecePlaceDelay(1),
timerStarted(false), totalLinesCleared(0), level(0), gameLost(false), gravity(0.8) {

	tiles = new Tile * [rows];
	for (int i = 0; i < rows; ++i)
		tiles[i] = new Tile[columns];

	for (int y = 0; y < columns; y++)
		for (int x = 0; x < rows; x++)
			tiles[x][y].SetCords(x, y);

	size = rows * columns;
	fallSpeed = 1.0f;

	curPiece = Piece(bag.PullPiece());
	heldPiece = Piece(7);
	nextPiece = Piece(bag.GetNextPiece());

	//audio initialization
	audioEngine.Create();
	rotate.Create("../SoundFX/Rotation.wav", audioEngine, .075f);
	collide.Create("../SoundFX/BlockPlaced.wav", audioEngine, 1);
	move.Create("../SoundFX/MovePling.wav", audioEngine, .075f);
	clear.Create("../SoundFX/LineClear.wav", audioEngine, .25f);
	bagging.Create("../SoundFX/Bagging.wav", audioEngine, .15f);
	lose.Create("../SoundFX/Lose.wav", audioEngine, .75f);

	score = {};

	Update();

}

Board::~Board() {

	for (int i = 0; i < rows; ++i)
		delete[] tiles[i];

	delete[] tiles;

	curPiece.~Piece();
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
		if (!((curPiece.GetY() + curPiece.offsetsY[i]) > 0 && curPiece.GetY() + curPiece.offsetsY[i] < rows && !tiles[curPiece.GetY() + curPiece.offsetsY[i] - 1][curPiece.GetX() + curPiece.offsetsX[i]].GetState()))
			moveable = false;


	if (moveable && !checkOnly) {
		curPiece.SetY(curPiece.GetY() - 1);
		Update();
	}

	return moveable;
}

bool Board::MovePieceDown(bool checkOnly) {
	bool moveable = true;

	for (int i = 0; i < 4; i++)
		if (!((curPiece.GetY() + curPiece.offsetsY[i]) < rows - 1 && !tiles[curPiece.GetY() + curPiece.offsetsY[i] + 1][curPiece.GetX() + curPiece.offsetsX[i]].GetState()))
			moveable = false;

	if (moveable && !checkOnly) {
		curPiece.SetY(curPiece.GetY() + 1);
		Update();
		if (!MovePieceDown(true))
			TryPlacePiece();
	}
	else if (!checkOnly) {
		TryPlacePiece();
	}

	return moveable;
}

bool Board::MovePieceLeft(bool checkOnly) {

	bool moveable = true;
	for (int i = 0; i < 4; i++) {
		int newX = curPiece.GetX() + curPiece.offsetsX[i] - 1;
		int newY = curPiece.GetY() + curPiece.offsetsY[i];

		if (newX >= 0 && newX < columns - 1 && newY >= 0 && newY < rows) {
			if (tiles[newY][newX].GetState())
				moveable = false;
		}
		else if (newX < 0 || newX > columns - 1)
			moveable = false;

	}

	if (moveable && !checkOnly) {
		curPiece.SetX(curPiece.GetX() - 1);
		Update();
	}
	else if (!checkOnly) {
		collide.Play();
	}

	return moveable;
}

bool Board::MovePieceRight(bool checkOnly) {

	bool moveable = true;
	for (int i = 0; i < 4; i++) {
		int newX = curPiece.GetX() + curPiece.offsetsX[i] + 1;
		int newY = curPiece.GetY() + curPiece.offsetsY[i];

		if (newX >= 0 && newX < columns - 1 && newY >= 0 && newY < rows) {
			if (tiles[newY][newX].GetState())
				moveable = false;
		}
		else if (newX < 0 || newX > columns - 1)
			moveable = false;

	}

	if (moveable && !checkOnly) {
		curPiece.SetX(curPiece.GetX() + 1);
		Update();
	}
	else if (!checkOnly) {
		collide.Play();
	}

	return moveable;
}

void Board::RotatePieceClockwise() {

	if (curPiece.type == Piece::O)
		return;

	Piece copyPiece = curPiece;

	if (curPiece.type == Piece::I) {
		switch (curPiece.rotation) {
		case 0:
			curPiece.rotation = 3;

			curPiece.offsetsX[0] = 0;
			curPiece.offsetsY[0] = 1;

			curPiece.offsetsX[1] = 0;
			curPiece.offsetsY[1] = 0;

			curPiece.offsetsX[2] = 0;
			curPiece.offsetsY[2] = -1;

			curPiece.offsetsX[3] = 0;
			curPiece.offsetsY[3] = -2;

			break;
		case 1:
			curPiece.rotation = 0;

			curPiece.offsetsX[0] = -1;
			curPiece.offsetsY[0] = 0;

			curPiece.offsetsX[1] = 0;
			curPiece.offsetsY[1] = 0;

			curPiece.offsetsX[2] = 1;
			curPiece.offsetsY[2] = 0;

			curPiece.offsetsX[3] = 2;
			curPiece.offsetsY[3] = 0;

			break;
		case 2:
			curPiece.rotation = 1;

			curPiece.offsetsX[0] = 1;
			curPiece.offsetsY[0] = 1;

			curPiece.offsetsX[1] = 1;
			curPiece.offsetsY[1] = 0;

			curPiece.offsetsX[2] = 1;
			curPiece.offsetsY[2] = -1;

			curPiece.offsetsX[3] = 1;
			curPiece.offsetsY[3] = -2;

			break;
		case 3:
			curPiece.rotation = 2;

			curPiece.offsetsX[0] = 2;
			curPiece.offsetsY[0] = -1;

			curPiece.offsetsX[1] = 1;
			curPiece.offsetsY[1] = -1;

			curPiece.offsetsX[2] = 0;
			curPiece.offsetsY[2] = -1;

			curPiece.offsetsX[3] = -1;
			curPiece.offsetsY[3] = -1;
			break;
		default:
			break;
		}
	}

	if (curPiece.type != Piece::I)
		for (int i = 0; i < 4; i++) {
			std::swap(curPiece.offsetsX[i], curPiece.offsetsY[i]);
			curPiece.offsetsX[i] *= -1;
		}

	bool needsWallKick = false;
	for (int i = 0; i < 4; i++) {
		int newX = curPiece.GetX() + curPiece.offsetsX[i];
		int newY = curPiece.GetY() + curPiece.offsetsY[i];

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

	bool needsFloorKick = false;
	for (int i = 0; i < 4; i++) {
		int newX = curPiece.GetX() + curPiece.offsetsX[i];
		int newY = curPiece.GetY() + curPiece.offsetsY[i];

		if (newX >= 0 && newX < columns - 1 && newY >= 0 && newY < rows) {
			if (tiles[newY][newX].GetState())
				needsFloorKick = true;
		}
		else if (newX < 0 || newX > columns - 1 || newY < 0 || newY > rows - 1)
			needsFloorKick = true;
	}

	//floor kick check
	if (needsFloorKick && MovePieceUp(true))
		if (MovePieceUp()) {
			if (curPiece.CanFloorKick()) {
				copyPiece.FloorKicked();
				curPiece.FloorKicked();
				timerStarted = false;
			}
			needsFloorKick = false;
		}

	if (needsWallKick || needsFloorKick) {
		curPiece = copyPiece;
		collide.Play();
		return;
	}

	rotate.Play();
	Update();

}

void Board::RotatePieceCounterClockwise() {

	if (curPiece.type == Piece::O)
		return;

	Piece copyPiece = curPiece;

	if (curPiece.type != Piece::I)
		for (int i = 0; i < 4; i++) {
			std::swap(curPiece.offsetsX[i], curPiece.offsetsY[i]);
			curPiece.offsetsY[i] *= -1;
		}

	if (curPiece.type == Piece::I) {
		switch (curPiece.rotation) {
		case 0:
			curPiece.rotation = 1;

			curPiece.offsetsX[0] = 1;
			curPiece.offsetsY[0] = 1;

			curPiece.offsetsX[1] = 1;
			curPiece.offsetsY[1] = 0;

			curPiece.offsetsX[2] = 1;
			curPiece.offsetsY[2] = -1;

			curPiece.offsetsX[3] = 1;
			curPiece.offsetsY[3] = -2;



			break;
		case 1:
			curPiece.rotation = 2;

			curPiece.offsetsX[0] = 2;
			curPiece.offsetsY[0] = -1;

			curPiece.offsetsX[1] = 1;
			curPiece.offsetsY[1] = -1;

			curPiece.offsetsX[2] = 0;
			curPiece.offsetsY[2] = -1;

			curPiece.offsetsX[3] = -1;
			curPiece.offsetsY[3] = -1;



			break;
		case 2:
			curPiece.rotation = 3;

			curPiece.offsetsX[0] = 0;
			curPiece.offsetsY[0] = 1;

			curPiece.offsetsX[1] = 0;
			curPiece.offsetsY[1] = 0;

			curPiece.offsetsX[2] = 0;
			curPiece.offsetsY[2] = -1;

			curPiece.offsetsX[3] = 0;
			curPiece.offsetsY[3] = -2;

			break;
		case 3:
			curPiece.rotation = 0;

			curPiece.offsetsX[0] = -1;
			curPiece.offsetsY[0] = 0;

			curPiece.offsetsX[1] = 0;
			curPiece.offsetsY[1] = 0;

			curPiece.offsetsX[2] = 1;
			curPiece.offsetsY[2] = 0;

			curPiece.offsetsX[3] = 2;
			curPiece.offsetsY[3] = 0;

			break;
		default:
			break;
		}
	}

	bool needsWallKick = false;
	for (int i = 0; i < 4; i++) {
		int newX = curPiece.GetX() + curPiece.offsetsX[i];
		int newY = curPiece.GetY() + curPiece.offsetsY[i];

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

	bool needsFloorKick = false;
	for (int i = 0; i < 4; i++) {
		int newX = curPiece.GetX() + curPiece.offsetsX[i];
		int newY = curPiece.GetY() + curPiece.offsetsY[i];

		if (newX >= 0 && newX < columns - 1 && newY >= 0 && newY < rows) {
			if (tiles[newY][newX].GetState())
				needsFloorKick = true;
		}
		else if (newX < 0 || newX > columns - 1 || newY < 0 || newY > rows - 1)
			needsFloorKick = true;
	}

	//floor kick check
	if (needsFloorKick && MovePieceUp(true))
		if (MovePieceUp()) {
			if (curPiece.CanFloorKick()) {
				copyPiece.FloorKicked();
				curPiece.FloorKicked();
				timerStarted = false;
			}
			needsFloorKick = false;
		}


	if (needsWallKick || needsFloorKick) {
		curPiece = copyPiece;
		collide.Play();
		return;
	}

	Update();

}

void Board::TryPlacePiece() {
	if (!timerStarted) {
		startTime = std::chrono::steady_clock::now();
		timerStarted = true;
	}
	else {
		auto elapsedTime = std::chrono::steady_clock::now() - startTime;
		if (elapsedTime >= std::chrono::seconds(piecePlaceDelay)) {
			PlacePiece();
		}
	}
}

void Board::PlacePiece() {

	timerStarted = false;

	for (int i = 0; i < 4; i++) {
		tiles[curPiece.GetY() + curPiece.offsetsY[i]][curPiece.GetX() + curPiece.offsetsX[i]].SetColor(curPiece.GetColor());
		tiles[curPiece.GetY() + curPiece.offsetsY[i]][curPiece.GetX() + curPiece.offsetsX[i]].SetState(true);
	}

	curPiece = Piece(bag.PullPiece());
	nextPiece = Piece(bag.GetNextPiece());

	ClearLines();

	Update();
}

void Board::HardDrop() {
	timerStarted = false;

	collide.Play();
	while (MovePieceDown(true))
		MovePieceDown();
	PlacePiece();
}

void Board::ClearLines() {
	int linesCleared = 0;

	for (int curRow = 0; curRow < rows; curRow++) {
		bool clear = true;

		for (int column = 0; column < columns; column++)
			if (!tiles[curRow][column].GetState())
				clear = false;

		if (clear) {
			for (int column = 0; column < columns; column++)
				for (int rowsAbove = curRow; rowsAbove > 0; rowsAbove--) {
					tiles[rowsAbove][column].SetColor(tiles[rowsAbove - 1][column].GetColor());
					tiles[rowsAbove][column].SetState(tiles[rowsAbove - 1][column].GetState());
				}
			linesCleared++;
		}
	}

	score.AddScore(linesCleared);
	totalLinesCleared += linesCleared;
	level = std::floor(totalLinesCleared / 4); // 10

	switch (level) {
	case 0:
		gravity = 0.8;
		break;
	case 1: // 0.716
		gravity = 0.716;
		break;
	case 2: // 0.63
		gravity = 0.63;
		break;
	case 3: // 0.55
		gravity = 0.55;
		break;
	case 4: // 0.46
		gravity = 0.46;
		break;
	case 5: // 0.383
		gravity = 0.383;
		break;
	case 6:
		gravity = 0.3;
		break;
	case 7:
		gravity = 0.216;
		break;
	case 8:
		gravity = 0.13;
		break;
	case 9:
		gravity = 0.1;
		break;
	case 10:
	case 11:
	case 12:
		gravity = 0.083;
		break;
	case 13:
	case 14:
	case 15:
		gravity = 0.06;
		break;
	case 16:
	case 17:
	case 18:
		gravity = 0.05;
		break;
	case 19:
	case 20:
	default:
		gravity = 0.03;
		break;
	}
	if (linesCleared > 0) {
		clear.Play();
	}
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
		heldPiece = curPiece;
		curPiece = Piece(bag.PullPiece());
		curPiece.Held();
		bagging.Play();
		timerStarted = false;
	}
	else if (heldPiece.type != Piece::Default && curPiece.CanHold()) {
		curPiece.Held();
		std::swap(heldPiece, curPiece);
		curPiece.SetX((curPiece.gameConfig->at("Board").at("col").as<float>() / 2) - 1);
		curPiece.SetY(2);
		bagging.Play();
		timerStarted = false;
	}
	Update();
}

void Board::SetTileState(int index, bool state) {
	GetTile(index).SetState(state);
}

void Board::SetTileState(int row, int column, bool state) {
	GetTile(row, column).SetState(state);
}

void Board::SetGravity(float speed) {
	gravity = speed;
}

int Board::GetRowCount() {
	return rows;
}

int Board::GetColumnCount() {
	return columns;
}

float Board::GetGravity() {
	return gravity;
}

bool Board::GetGameLost() {
	return gameLost;
}

int Board::GetLevel() {
	return level;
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

std::string* Board::GetBagPieces() {
	return bag.GetPieces();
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