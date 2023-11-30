#include "ColorMe.h"

ColorMe::ColorMe() {
	color = 0x0CC76AFF;
}

ColorMe::~ColorMe() {
}

void ColorMe::SwitchColor() {
	if (color == 0x0CC76AFF)
		color = 0xFF00E4FF;
	else
		color = 0x0CC76AFF;
}

void ColorMe::SetColor(unsigned int color) {
	this->color = color;
}

unsigned int ColorMe::GetColor() {
	return color;
}
