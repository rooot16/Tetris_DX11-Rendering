#pragma once
//#include "Board.h"

class Score {
private:
public:
	float value = 0;
	float prevVal = value;
	Score();
	~Score();
	float GetScore();
	float AddScore(int linesCleared);
};