#include "PlayerLogic.h"
#include "../Components/Identification.h"
#include "../Components/Physics.h"
#include "../Components/Visuals.h"
#include "../Components/Gameplay.h"
#include "../Entities/Prefabs.h"
#include "../Events/Playevents.h"

using namespace ESG; // Example Space Game
using namespace GW::INPUT; // input libs
using namespace GW::AUDIO; // audio libs

// Connects logic to traverse any players and allow a controller to manipulate them
bool ESG::PlayerLogic::Init(	std::shared_ptr<flecs::world> _game, 
							std::weak_ptr<const GameConfig> _gameConfig, 
							GW::INPUT::GInput _immediateInput, 
							GW::INPUT::GBufferedInput _bufferedInput, 
							GW::INPUT::GController _controllerInput,
							GW::CORE::GEventGenerator _eventPusher,
							LevelLogic* _leveLogic,
							D3D11RendererLogic* _rendererLogic
							)
{
	// save a handle to the ECS & game settings
	game = _game;
	gameConfig = _gameConfig;
	immediateInput = _immediateInput;
	bufferedInput = _bufferedInput;
	controllerInput =	_controllerInput;
	levelLogic = _leveLogic;
	rendererLogic = _rendererLogic;

	// Init any helper systems required for this task
	std::shared_ptr<const GameConfig> readCfg = gameConfig.lock();
	// add logic for updating players
	playerSystem = game->system<>("Player System")
		.iter([this](flecs::iter it) {
		// process any cached button events after the loop (happens multiple times per frame)
		ProcessInputEvents(it.world());
	});

	// Create an event cache for when the spacebar/'A' button is pressed
	pressEvents.Create(Max_Frame_Events); // even 32 is probably overkill for one frame
		
	// register for keyboard and controller events
	bufferedInput.Register(pressEvents);
	controllerInput.Register(pressEvents);

	// create the on explode handler
	//onExplode.Create([this](const GW::GEvent& e) {
	//	ESG::PLAY_EVENT event; ESG::PLAY_EVENT_DATA eventData;
	//	if (+e.Read(event, eventData)) {
	//		// only in here if event matches
	//		std::cout << "Enemy Was Destroyed!\n";
	//	}
	//});
	//_eventPusher.Register(onExplode);

	return true;
}

// Free any resources used to run this system
bool ESG::PlayerLogic::Shutdown()
{
	playerSystem.destruct();
	game.reset();
	gameConfig.reset();

	return true;
}

// Toggle if a system's Logic is actively running
bool ESG::PlayerLogic::Activate(bool runSystem)
{
	if (playerSystem.is_alive()) {
		(runSystem) ? 
			playerSystem.enable() 
			: playerSystem.disable();
		return true;
	}
	return false;
}

bool ESG::PlayerLogic::ProcessInputEvents(flecs::world& stage)
{
	//key hold down----------------------------------------------------
	float input = 0;
	immediateInput.GetState(G_KEY_LEFT, input);
	if (input == 1)
	{
		
	}

	immediateInput.GetState(G_KEY_RIGHT, input);
	if (input == 1)
	{
		
	}
	//-----------------------------------------------------------------

	// pull any waiting events from the event cache and process them
	GW::GEvent event;
	while (+pressEvents.Pop(event)) {

		GController::Events controller;
		GController::EVENT_DATA c_data;
		GBufferedInput::Events keyboard;
		GBufferedInput::EVENT_DATA k_data;
		// these will only happen when needed
		if (+event.Read(keyboard, k_data)) {
			if (keyboard == GBufferedInput::Events::KEYPRESSED) {

				if (k_data.data == G_KEY_NUMPAD_4) {
					levelLogic->GetBoard()->MovePieceLeft();
				}
				if (k_data.data == G_KEY_NUMPAD_6)
				{
					levelLogic->GetBoard()->MovePieceRight();
				}
				if (k_data.data == G_KEY_NUMPAD_2)
				{
					levelLogic->GetBoard()->MovePieceDown();
				}
				if (k_data.data == G_KEY_NUMPAD_8)
				{
					levelLogic->GetBoard()->MovePieceUp();
				}
				if (k_data.data == G_KEY_SPACE)
				{
					levelLogic->GetBoard()->PlacePiece();
				}
			}
		}
		else if (+event.Read(controller, c_data)) {
			if (controller == GController::Events::CONTROLLERBUTTONVALUECHANGED) {
				if (c_data.inputValue > 0 && c_data.inputCode == G_SOUTH_BTN)
				{

				}	
			}
		}
	}
	return true;
}