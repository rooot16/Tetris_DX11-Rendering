#pragma once
#ifndef HUDLOGIC_H
#define HUDLOGIC_H
#include "../Components/Visuals.h"
#include "LevelLogic.h"

namespace ESG
{
	class HUDLogic
	{
		// shared connection to the main ECS engine
		std::shared_ptr<flecs::world> game;
		LevelLogic* levelLogic;

	public:
		// attach the required logic to the ECS 
		void Init(std::shared_ptr<flecs::world> _game, LevelLogic* _levelLogic);
		// control if the system is actively running
		void Activate(bool runSystem);
		// release any resources allocated by the system
		void Shutdown();
	};
}


#endif