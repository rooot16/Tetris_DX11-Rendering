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

		GW::INPUT::GInput immediateInput;
		GW::INPUT::GBufferedInput bufferedInput;
		GW::INPUT::GController controllerInput;
		GW::CORE::GEventCache pressEvents;

		void ProcessInputEvents(flecs::world& stage);

	public:
		// attach the required logic to the ECS 
		void Init(
			std::shared_ptr<flecs::world> _game, 
			LevelLogic* _levelLogic, 
			GW::INPUT::GInput _immediateInput,
			GW::INPUT::GBufferedInput _bufferedInput,
			GW::INPUT::GController _controllerInput);
		// control if the system is actively running
		void Activate(bool runSystem);
		// release any resources allocated by the system
		void Shutdown();
	};
}


#endif