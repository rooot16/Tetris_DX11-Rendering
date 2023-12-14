#pragma once
#ifndef HUDLOGIC_H
#define HUDLOGIC_H
#include "../Components/Visuals.h"
#include "../Components/Identification.h"
#include "../GameConfig.h"
#include "LevelLogic.h"
#include "D3d11RendererLogic.h"
#include "PlayerLogic.h"

namespace Tetris
{
	class HUDLogic
	{
		// shared connection to the main ECS engine
		std::shared_ptr<flecs::world> game;
		LevelLogic* levelLogic;
		D3D11RendererLogic* rendererLogic;
		PlayerLogic* playerLogic;
		std::weak_ptr<const GameConfig> gameConfig;
		GW::SYSTEM::GWindow window;
		GW::GRAPHICS::GDirectX11Surface d3d;

		GW::INPUT::GInput immediateInput;
		GW::INPUT::GBufferedInput bufferedInput;
		GW::INPUT::GController controllerInput;
		GW::CORE::GEventCache pressEvents;

		GW::SYSTEM::GDaemon timedEvents;

		unsigned int windowWidth;
		unsigned int windowHeight;
		unsigned int windowX;
		unsigned int windowY;

		float deltaTime = 0;
		float lastTime = 0;
		float logoTimer = 0;
		float logoTime = 5;
		int highScore = 0;

		float dummyBlockTimer = 0;

		ini::IniFile iniFile;

		void ProcessInputEvents(flecs::world& stage);
		void ProcessChoose(flecs::world& stage, flecs::entity& entity, GW::INPUT::GBufferedInput::EVENT_DATA k_data);

		void Restart();
		void ResetPauseHUD();
		void ResetLoseHUD();
		void BackToLogo();
		void BackToMainMenu();
		void ChangeScreenStyle();
	public:
		// attach the required logic to the ECS 
		void Init(
			std::shared_ptr<flecs::world> _game, 
			std::weak_ptr<const GameConfig> _gameConfig,
			LevelLogic* _levelLogic, 
			D3D11RendererLogic* _rendererLogic,
			PlayerLogic* _playerLogic,
			GW::INPUT::GInput _immediateInput,
			GW::INPUT::GBufferedInput _bufferedInput,
			GW::INPUT::GController _controllerInput,
			GW::SYSTEM::GWindow _window,
			GW::GRAPHICS::GDirectX11Surface _d3d);
		// control if the system is actively running
		void Activate(bool runSystem);
		// release any resources allocated by the system
		void Shutdown();
	};
}


#endif