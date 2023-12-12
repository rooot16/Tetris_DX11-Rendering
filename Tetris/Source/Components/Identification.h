// define all ECS components related to identification
#include "../h2bParser.h"
#ifndef IDENTIFICATION_H
#define IDENTIFICATION_H

// example space game (avoid name collisions)
namespace ESG
{
	struct Player {};
	struct Bullet {};
	struct Enemy {};
	struct DummyBlock {};
	struct Lives {};
	struct Name { std::string name; };
	struct Coordinate { int x; int y; };
	struct ControllerID {
		unsigned index = 0;
	};
};

#endif