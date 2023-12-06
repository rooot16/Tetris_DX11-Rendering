#include "Score.h"

Score::Score()
{

}


float Score::AddScore(int linesCleared)
{
	
	if (linesCleared <= 3)
		value += linesCleared * 100;
	else if (linesCleared == 4)
		value += 800;
	return value;
}

float Score::GetScore()
{
	return value;
}

Score::~Score(){}


