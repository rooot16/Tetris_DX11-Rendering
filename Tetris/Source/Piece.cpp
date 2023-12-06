#include "Piece.h"

Piece::Piece(int type) : y(2), color({ 0,0,0 }), canHold(true), rotation(0) {

	switch (type) {
	case Piece::O:
		this->type = Type::O;
		color = { 1, 1, 0 };
		offsetsX[0] = 0;
		offsetsY[0] = 0;

		offsetsX[1] = 0;
		offsetsY[1] = 1;

		offsetsX[2] = 1;
		offsetsY[2] = 1;

		offsetsX[3] = 1;
		offsetsY[3] = 0;

		floorKicks = 2;

		break;

	case Piece::T:
		this->type = Type::T;
		color = { 1, 0, 1 };

		offsetsX[0] = 0;
		offsetsY[0] = 0;

		offsetsX[1] = -1;
		offsetsY[1] = 0;

		offsetsX[2] = 0;
		offsetsY[2] = 1;

		offsetsX[3] = 1;
		offsetsY[3] = 0;

		floorKicks = 2;

		break;

	case Piece::I:
		this->type = Type::I;
		color = { 0, 1, 1 };

		offsetsX[0] = 0;
		offsetsY[0] = 0;

		offsetsX[1] = -1;
		offsetsY[1] = 0;

		offsetsX[2] = 1;
		offsetsY[2] = 0;

		offsetsX[3] = 2;
		offsetsY[3] = 0;

		floorKicks = 3;
		rotation = 2;

		break;

	case Piece::L:
		this->type = Type::L;
		color = { 0, 0, 1 };

		offsetsX[0] = 0;
		offsetsY[0] = 0;

		offsetsX[1] = 0;
		offsetsY[1] = 1;

		offsetsX[2] = 0;
		offsetsY[2] = -1;

		offsetsX[3] = -1;
		offsetsY[3] = 1;

		floorKicks = 2;

		break;

	case Piece::J:
		this->type = Type::J;
		color = { 1, 0.6, 0 };

		offsetsX[0] = 0;
		offsetsY[0] = 0;

		offsetsX[1] = 0;
		offsetsY[1] = 1;

		offsetsX[2] = 0;
		offsetsY[2] = -1;

		offsetsX[3] = 1;
		offsetsY[3] = 1;

		floorKicks = 2;

		break;

	case Piece::S:
		this->type = Type::S;
		color = { 1, 0, 0 };

		offsetsX[0] = 0;
		offsetsY[0] = 0;

		offsetsX[1] = -1;
		offsetsY[1] = 0;

		offsetsX[2] = 0;
		offsetsY[2] = 1;

		offsetsX[3] = 1;
		offsetsY[3] = 1;

		floorKicks = 2;

		break;

	case Piece::Z:
		this->type = Type::Z;
		color = { 0, 1, 0 };

		offsetsX[0] = 0;
		offsetsY[0] = 0;

		offsetsX[1] = 0;
		offsetsY[1] = 1;

		offsetsX[2] = -1;
		offsetsY[2] = 1;

		offsetsX[3] = 1;
		offsetsY[3] = 0;

		floorKicks = 2;

		break;

	default:
		this->type = Type::Default;
		color = { 1, 1, 1 };

		offsetsX[0] = 0;
		offsetsY[0] = 0;

		offsetsX[1] = 0;
		offsetsY[1] = 0;

		offsetsX[2] = 0;
		offsetsY[2] = 0;

		offsetsX[3] = 0;
		offsetsY[3] = 0;

		floorKicks = 2;

		break;
	}

	gameConfig = std::make_shared<GameConfig>();
	float columns = gameConfig->at("Board").at("col").as<float>();
	float rows = gameConfig->at("Board").at("row").as<float>();

	x = columns / 2;
}

//TODO: Set staring pos to top middle
Piece::Piece() : x(0), y(0), type(Type::Default), color({ 1,1,1 }), rotation(0) {

	for (int i = 0; i < 4; i++) {
		offsetsX[i] = 0;
		offsetsY[i] = 0;
	}
}

Piece::~Piece() {

}

void Piece::SetX(const int x) {
	this->x = x;
}

void Piece::SetY(const int y) {
	this->y = y;
}

int Piece::GetX() {
	return x;
}

int Piece::GetY() {
	return y;
}

bool Piece::IsO() {
	if (this->type == Type::O)
		return true;

	return false;
}

void Piece::FloorKicked() {
	floorKicks--;
}

bool Piece::CanFloorKick() {
	if (floorKicks > 0)
		return true;
	else
		return false;
}

void Piece::Held() {
	canHold = false;
}

bool Piece::CanHold() {
	return canHold;
}

GW::MATH2D::GVECTOR3F Piece::GetColor() {
	return color;
}
