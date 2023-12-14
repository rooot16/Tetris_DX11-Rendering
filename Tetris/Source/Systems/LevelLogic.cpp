#include <random>
#include "LevelLogic.h"
#include "../Components/Identification.h"
#include "../Components/Physics.h"
#include "../Entities/Prefabs.h"
#include "../Utils/Macros.h"
#include "../Components/Visuals.h"

using namespace Tetris; // Example Space Game

// Connects logic to traverse any players and allow a controller to manipulate them
bool Tetris::LevelLogic::Init(std::shared_ptr<flecs::world> _game,
	std::weak_ptr<const GameConfig> _gameConfig,
	GW::AUDIO::GAudio _audioEngine)
{
	// save a handle to the ECS & game settings
	game = _game;
	gameConfig = _gameConfig;
	audioEngine = _audioEngine;
	char path;
	// create an asynchronus version of the world
	//gameAsync = game->async_stage(); // just used for adding stuff, don't try to read data
	//gameLock.Create();
	// Pull enemy Y start location from config file

	//InitBoard();

	// create a system the runs at the end of the frame only once to merge async changes
	struct LevelSystem {}; // local definition so we control iteration counts
	game->entity("Level System").add<LevelSystem>();
	// only happens once per frame at the very start of the frame
	game->system<LevelSystem>().kind(flecs::OnLoad) // first defined phase
		.each([this](flecs::entity e, LevelSystem& s)
			{
				deltaTime = game->time() - lastTime;
				blockDropTimer += deltaTime;

				if (board)
				{
					float temp = board->GetGravity();
					if (blockDropTimer > temp)
					{
						board->MovePieceDown();
						blockDropTimer = 0;
					}
				}
				

				//// merge any waiting changes from the last frame that happened on other threads
				//gameLock.LockSyncWrite();
				//gameAsync.merge();
				//gameLock.UnlockSyncWrite();

				lastTime = game->time();
			});
	timedEvents.Create(1000, [this]()
		{
			if (game->entity("Level System").enabled())
			{
				if (timerSecond + 1 >= 60)
				{
					timerSecond = 0;
					timerMinute++;
				}
				else
				{
					timerSecond++;
				}
			}
		}, 1000); // wait 5 seconds to start enemy wave
	// Load and play level one's music
	switch (rand() % 2 + 1)
	{ 
	case 1:
		currentTrack.Create("../Music/TetrisPiano.wav", audioEngine, 0.15f);
			break;
	case 2:
		currentTrack.Create("../Music/PuzzleLoop.wav", audioEngine, 0.5f);
			break;
	default:
		currentTrack.Create("../Music/TetrisPiano.wav", audioEngine, 0.15f);
	}
	currentTrack.Play(true);

	return true;
}

// Free any resources used to run this system
bool Tetris::LevelLogic::Shutdown()
{
	timedEvents = nullptr; // stop adding enemies
	//gameAsync.merge(); // get rid of any remaining commands
	game->entity("Level System").destruct();
	// invalidate the shared pointers
	game.reset();
	gameConfig.reset();
	return true;
}

// Toggle if a system's Logic is actively running
bool Tetris::LevelLogic::Activate(bool runSystem)
{
	if (runSystem)
	{
		game->entity("Level System").enable();
	}
	else
	{
		game->entity("Level System").disable();
	}
	return false;
}

void Tetris::LevelLogic::InitBoard(int _row, int _col)
{
	timerSecond = 0;
	timerMinute = 0;
	//gameLock.LockSyncWrite();
	if (board != nullptr)
	{
		delete board;
	}
	game->each([](flecs::entity e, Name& n)
		{
			if (n.name == "Block" || n.name == "Wall")
			{
				e.destruct();
			}
		});

	std::shared_ptr<const GameConfig> readCfg = gameConfig.lock();
	int row = (*readCfg).at("Board").at("row").as<int>();
	int col = (*readCfg).at("Board").at("col").as<int>();
	if (_row > 0 && _col > 0)
	{
		row = _row;
		col = _col;
	}

	int height = row;
	int width = col;
	for (int i = 0; i < height; i++)
	{
		flecs::entity et1;
		flecs::entity wall;

		//left walls
		//RetreivePrefab("Wall", wall);
		//gameAsync.entity().is_a(wall)
		//	.set<Position>({ -(width + 1) * 1.0f, (height - 1) + i * -2.0f });

		for (int j = 0; j < width; j++)
		{
			//if (i == 0)//top walls
			//{
			//	RetreivePrefab("Wall", wall);
			//	gameAsync.entity().is_a(wall)
			//		.set<Position>({ -(width - 1) + j * 2.0f, (height + 1) + i * -2.0f });
			//	if (j == 0)//top left wall
			//	{
			//		RetreivePrefab("Wall", wall);
			//		gameAsync.entity().is_a(wall)
			//			.set<Position>({ -(width + 1) + j * 2.0f, (height + 1) + i * -2.0f });
			//	}
			//	if (j == width - 1)//top right wall
			//	{
			//		RetreivePrefab("Wall", wall);
			//		gameAsync.entity().is_a(wall)
			//			.set<Position>({ -(width - 3) + j * 2.0f, (height + 1) + i * -2.0f });
			//	}
			//}
			//if (i == height - 1)//bottom walls
			//{
			//	RetreivePrefab("Wall", wall);
			//	gameAsync.entity().is_a(wall)
			//		.set<Position>({ -(width - 1) + j * 2.0f, (height - 3) + i * -2.0f });
			//	if (j == 0)//bottom left wall
			//	{
			//		RetreivePrefab("Wall", wall);
			//		gameAsync.entity().is_a(wall)
			//			.set<Position>({ -(width + 1) + j * 2.0f, (height - 3) + i * -2.0f });
			//	}
			//	if (j == width - 1)//bottom right wall
			//	{
			//		RetreivePrefab("Wall", wall);
			//		gameAsync.entity().is_a(wall)
			//			.set<Position>({ -(width - 3) + j * 2.0f, (height - 3) + i * -2.0f });
			//	}
			//}
			if (RetreivePrefab("Block", et1))
			{
				game->entity().is_a(et1)
					.set<Position>({ -(width - 1) + j * 2.0f, (height - 1) + i * -2.0f , -5})
					.set<Coordinate>({ j, i });
			}
		}
		//right walls
		//gameAsync.entity().is_a(wall)
		//	.set<Position>({ (width + 1) * 1.0f, (height - 1) + i * -2.0f });
	}
	board = new Board(row, col);
	//gameLock.UnlockSyncWrite();
}

void Tetris::LevelLogic::ClearBoard()
{
	if (board != nullptr)
	{
		delete board;
		board = nullptr;
	}
	
}

GW::MATH2D::GVECTOR2F Tetris::LevelLogic::GetTimer()
{
	return { timerSecond, timerMinute };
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