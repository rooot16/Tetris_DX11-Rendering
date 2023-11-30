#include "ColorMe.h"

ColorMe::ColorMe() {
	R = 0x0C;
	G = 0xC7;
	B = 0x6A;
	A = 0xFF;

}

ColorMe::~ColorMe() {
}

void ColorMe::SwitchColor() {
	if (R == 0x0C) {
		R = 0xFF;
		G = 0x00;
		B = 0xE4;
		A = 0xFF;
	}
	else {
		R = 0x0C;
		G = 0xC7;
		B = 0x6A;
		A = 0xFF;
	}
}

void ColorMe::SetColor(unsigned int R, unsigned int G, unsigned int B, unsigned int A) {
	this->R = R;
	this->G = G;
	this->B = B;
	this->A = A;
}

unsigned int ColorMe::GetR() {
	return R;
}

unsigned int ColorMe::GetG() {
	return G;
}

unsigned int ColorMe::GetB() {
	return B;
}

unsigned int ColorMe::GetA() {
	return A;
}
