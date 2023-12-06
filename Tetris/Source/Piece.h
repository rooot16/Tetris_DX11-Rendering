#pragma once
#include "GameConfig.h"

class Piece {
private:

	std::shared_ptr<GameConfig> gameConfig;

	int x;
	int y;

	bool canHold;

	int floorKicks;

	GW::MATH2D::GVECTOR3F color;


public:
	enum Type { O, T, I, L, J, S, Z, Default };
	Type type;

	int rotation;

	int offsetsX[4];
	int offsetsY[4];

	Piece(int type);
	Piece();
	~Piece();

	void SetX(const int x);
	void SetY(const int y);

	int GetX();
	int GetY();

	bool IsO();

	void FloorKicked();
	bool CanFloorKick();

	void Held();
	bool CanHold();

	GW::MATH2D::GVECTOR3F GetColor();
};
