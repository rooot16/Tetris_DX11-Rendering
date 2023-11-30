#include "ColorMe.h"

ColorMe::ColorMe() {
	R = 0.07;
	G = 1;
	B = 0;
	A = 1;

}

ColorMe::~ColorMe() {
}

void ColorMe::SwitchColor() {
	if (R == 0.07) {
		R = 1;
		G = 1;
		B = 0;
		A = 1;
	}
	else {
		R = 0.07;
		G = 0;
		B = 1;
		A = 0.07;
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
