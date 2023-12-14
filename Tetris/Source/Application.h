#ifndef APPLICATION_H
#define APPLICATION_H

// Contains our global game settings
#include "GameConfig.h"
// Load all entities+prefabs used by the game 
#include "Entities/EnemyData.h"
#include "Entities/HUDData.h"
// Include all systems used by the game and their associated components
#include "Systems/PlayerLogic.h"
#include "Systems/D3d11RendererLogic.h"
#include "Systems/LevelLogic.h"
#include "Systems/PhysicsLogic.h"
#include "Systems/HUDLogic.h"
#include "UIs/UIRenderer.h"

// Allocates and runs all sub-systems essential to operating the game
class Application 
{
	// gateware libs used to access operating system
	GW::SYSTEM::GWindow window; // gateware multi-platform window
	GW::GRAPHICS::GDirectX11Surface d3d11; // gateware vulkan API wrapper
	GW::INPUT::GController gamePads; // controller support
	GW::INPUT::GInput immediateInput; // twitch keybaord/mouse
	GW::INPUT::GBufferedInput bufferedInput; // event keyboard/mouse
	GW::AUDIO::GAudio audioEngine; // can create music & sound effects
	// third-party gameplay & utility libraries
	std::shared_ptr<flecs::world> game; // ECS database for gameplay
	std::shared_ptr<GameConfig> gameConfig; // .ini file game settings
	// ECS Entities and Prefabs that need to be loaded
	Tetris::EnemyData enemies;
	Tetris::HUDData huds;
	// specific ECS systems used to run the game
	Tetris::PlayerLogic playerSystem;
	Tetris::D3D11RendererLogic dxRenderingSystem;
	Tetris::UIRenderer uiRenderingSystem;
	Tetris::LevelLogic levelSystem;
	Tetris::PhysicsLogic physicsSystem;
	Tetris::HUDLogic hudSystem;
	// EventGenerator for Game Events
	GW::CORE::GEventGenerator eventPusher;
	GW::CORE::GEventResponder msgs;

public:
	bool Init();
	bool Run();
	bool Shutdown();
private:
	bool InitWindow();
	bool InitInput();
	bool InitAudio();
	bool InitGraphics();
	bool InitEntities();
	bool InitSystems();
	bool GameLoop();
};

#endif 