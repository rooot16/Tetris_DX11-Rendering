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
	struct Lives {};
	struct Name { std::string name; };
	struct EntityMeshes { std::vector<H2B::MESH> meshes; };
	struct ControllerID {
		unsigned index = 0;
	};
};

#endif