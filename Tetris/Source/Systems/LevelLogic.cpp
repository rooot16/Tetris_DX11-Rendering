#include <random>
#include "LevelLogic.h"
#include "../Components/Identification.h"
#include "../Components/Physics.h"
#include "../Entities/Prefabs.h"
#include "../Utils/Macros.h"
#include "../Components/Visuals.h"

using namespace ESG; // Example Space Game

// Connects logic to traverse any players and allow a controller to manipulate them
bool ESG::LevelLogic::Init(	std::shared_ptr<flecs::world> _game,
							std::weak_ptr<const GameConfig> _gameConfig,
							GW::AUDIO::GAudio _audioEngine)
{
	// save a handle to the ECS & game settings
	game = _game;
	gameConfig = _gameConfig;
	audioEngine = _audioEngine;
	// create an asynchronus version of the world
	gameAsync = game->async_stage(); // just used for adding stuff, don't try to read data
	gameLock.Create();
	// Pull enemy Y start location from config file
	
	InitBoard();

	timedEvents.Create(1 * 1000, [this]()
		{
			//board->SetTileColor(
		}, 2); // wait 5 seconds to start enemy wave

	// create a system the runs at the end of the frame only once to merge async changes
	struct LevelSystem {}; // local definition so we control iteration counts
	game->entity("Level System").add<LevelSystem>();
	// only happens once per frame at the very start of the frame
	game->system<LevelSystem>().kind(flecs::OnLoad) // first defined phase
		.each([this](flecs::entity e, LevelSystem& s) {
		// merge any waiting changes from the last frame that happened on other threads
		gameLock.LockSyncWrite();
		gameAsync.merge();
		gameLock.UnlockSyncWrite();
	});

	// Load and play level one's music
	currentTrack.Create("../Music/Space Ambience.wav", audioEngine, 0.15f);
	currentTrack.Play(false);

	return true;
}

// Free any resources used to run this system
bool ESG::LevelLogic::Shutdown()
{
	timedEvents = nullptr; // stop adding enemies
	gameAsync.merge(); // get rid of any remaining commands
	game->entity("Level System").destruct();
	// invalidate the shared pointers
	game.reset();
	gameConfig.reset();
	return true;
}

// Toggle if a system's Logic is actively running
bool ESG::LevelLogic::Activate(bool runSystem)
{
	if (runSystem) {
		game->entity("Level System").enable();
	}
	else {
		game->entity("Level System").disable();
	}
	return false;
}

void ESG::LevelLogic::InitBoard()
{
	std::shared_ptr<const GameConfig> readCfg = gameConfig.lock();
	int col = (*readCfg).at("Board").at("col").as<int>();
	int row = (*readCfg).at("Board").at("row").as<int>();

	board = new Board(row, col);

	gameLock.LockSyncWrite();
	int height = row;
	int width = col;
	for (int i = 0; i < height; i++)
	{
		flecs::entity et1;
		flecs::entity wall;

		//left walls
		RetreivePrefab("Wall", wall);
		gameAsync.entity().is_a(wall)
			.set<Position>({ -(width + 1) * 1.0f, (height - 1) + i * -2.0f });

		for (int j = 0; j < width; j++)
		{
			if (i == 0)//top walls
			{
				RetreivePrefab("Wall", wall);
				gameAsync.entity().is_a(wall)
					.set<Position>({ -(width - 1) + j * 2.0f, (height + 1) + i * -2.0f });
				if (j == 0)//top left wall
				{
					RetreivePrefab("Wall", wall);
					gameAsync.entity().is_a(wall)
						.set<Position>({ -(width + 1) + j * 2.0f, (height + 1) + i * -2.0f });
				}
				if (j == width - 1)//top right wall
				{
					RetreivePrefab("Wall", wall);
					gameAsync.entity().is_a(wall)
						.set<Position>({ -(width - 3) + j * 2.0f, (height + 1) + i * -2.0f });
				}
			}
			if (i == height - 1)//bottom walls
			{
				RetreivePrefab("Wall", wall);
				gameAsync.entity().is_a(wall)
					.set<Position>({ -(width - 1) + j * 2.0f, (height - 3) + i * -2.0f });
				if (j == 0)//bottom left wall
				{
					RetreivePrefab("Wall", wall);
					gameAsync.entity().is_a(wall)
						.set<Position>({ -(width + 1) + j * 2.0f, (height - 3) + i * -2.0f });
				}
				if (j == width - 1)//bottom right wall
				{
					RetreivePrefab("Wall", wall);
					gameAsync.entity().is_a(wall)
						.set<Position>({ -(width - 3) + j * 2.0f, (height - 3) + i * -2.0f });
				}
			}
			if (RetreivePrefab("Block", et1))
			{
				gameAsync.entity().is_a(et1)
					.set<Position>({ -(width - 1) + j * 2.0f, (height - 1) + i * -2.0f })
					.set<Coordinate>({ i, j });
			}
		}
		//right walls
		gameAsync.entity().is_a(wall)
			.set<Position>({ (width + 1) * 1.0f, (height - 1) + i * -2.0f });
	}
	gameLock.UnlockSyncWrite();
}

// **** SAMPLE OF MULTI_THREADED USE ****
//flecs::world world; // main world
//flecs::world async_stage = world.async_stage();
//
//// From thread
//lock(async_stage_lock);
//flecs::entity e = async_stage.entity().child_of(parent)...
//unlock(async_stage_lock);
//
//// From main thread, periodic
//lock(async_stage_lock);
//async_stage.merge(); // merge all commands to main world
//unlock(async_stage_lock);