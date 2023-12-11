#include "Application.h"
// open some Gateware namespaces for conveinence 
// NEVER do this in a header file!
using namespace GW;
using namespace CORE;
using namespace SYSTEM;
using namespace GRAPHICS;

bool Application::Init() 
{
	eventPusher.Create();

	// load all game settigns
	gameConfig = std::make_shared<GameConfig>(); 
	// create the ECS system
	game = std::make_shared<flecs::world>();
	// init all other systems
	if (InitWindow() == false) 
		return false;
	if (InitInput() == false)
		return false;
	if (InitAudio() == false)
		return false;
	if (InitGraphics() == false)
		return false;
	if (InitEntities() == false)
		return false;
	if (InitSystems() == false)
		return false;
	return true;
}

bool Application::Run() 
{
	
	float clr[] = { 0, 0, 0, 1 };
	
	while (+window.ProcessWindowEvents())
	{
		//IDXGISwapChain* swap;
		//ID3D11DeviceContext* con;
		//ID3D11RenderTargetView* view;
		//ID3D11DepthStencilView* depth;
		//if (+d3d11.GetImmediateContext((void**)&con) &&
		//	+d3d11.GetRenderTargetView((void**)&view) &&
		//	+d3d11.GetDepthStencilView((void**)&depth) &&
		//	+d3d11.GetSwapchain((void**)&swap))
		//{
		//	con->ClearRenderTargetView(view, clr);
		//	con->ClearDepthStencilView(depth, D3D11_CLEAR_DEPTH, 1, 0);
		//	GameLoop();
		//	swap->Present(1, 0);
		//	// release incremented COM reference counts
		//	swap->Release();
		//	view->Release();
		//	depth->Release();
		//	con->Release();
		//}
		GameLoop();
	}
	
	return true;
}

bool Application::Shutdown() 
{
	// disconnect systems from global ECS
	if (playerSystem.Shutdown() == false)
		return false;
	if (levelSystem.Shutdown() == false)
		return false;
	if (dxRenderingSystem.Shutdown() == false)
		return false;
	if (physicsSystem.Shutdown() == false)
		return false;
	if (bulletSystem.Shutdown() == false)
		return false;
	if (enemySystem.Shutdown() == false)
		return false;
	hudSystem.Shutdown();

	return true;
}

bool Application::InitWindow()
{
	// grab settings
	int width = gameConfig->at("Window").at("width").as<int>();
	int height = gameConfig->at("Window").at("height").as<int>();
	int xstart = gameConfig->at("Window").at("xstart").as<int>();
	int ystart = gameConfig->at("Window").at("ystart").as<int>();
	std::string title = gameConfig->at("Window").at("title").as<std::string>();
	// open window
	if (+window.Create(xstart, ystart, width, height, GWindowStyle::WINDOWEDBORDERED) &&
		+window.SetWindowName(title.c_str())) {
		return true;
	}
	return false;
}

bool Application::InitInput()
{
	if (-gamePads.Create())
		return false;
	if (-immediateInput.Create(window))
		return false;
	if (-bufferedInput.Create(window))
		return false;
	return true;
}

bool Application::InitAudio()
{
	if (-audioEngine.Create())
		return false;
	return true;
}

bool Application::InitGraphics()
{
	
	if (+d3d11.Create(window, GW::GRAPHICS::DEPTH_BUFFER_SUPPORT))
	{
		msgs.Create([&](const GW::GEvent& e)
			{
				GW::SYSTEM::GWindow::Events q;
		if (+e.Read(q) && (q == GWindow::Events::RESIZE || q == GWindow::Events::MAXIMIZE))
			dxRenderingSystem.UpdatePerspectiveRatio();
			});
		window.Register(msgs);
	}
	return true;
}

bool Application::InitEntities()
{
	// Load bullet prefabs
	huds.Load(game, gameConfig);
	if (weapons.Load(game, gameConfig, audioEngine) == false)
		return false;
	// Load the player entities
	if (players.Load(game, gameConfig) == false)
		return false;
	// Load the enemy entities
	if (enemies.Load(game, gameConfig, audioEngine) == false)
		return false;

	return true;
}

bool Application::InitSystems()
 {
	// connect systems to global ECS
	uiRenderingSystem.Init(game, gameConfig, d3d11, window, &levelSystem);
	hudSystem.Init(game, gameConfig, &levelSystem, &dxRenderingSystem, &playerSystem, immediateInput, bufferedInput, gamePads, window, d3d11);
	if (levelSystem.Init(game, gameConfig, audioEngine) == false)
		return false;
	if (playerSystem.Init(	game, gameConfig, immediateInput, bufferedInput, 
							gamePads, audioEngine, &levelSystem, &dxRenderingSystem, &uiRenderingSystem) == false)
		return false;
	if (dxRenderingSystem.Init(game, gameConfig, d3d11, window, &levelSystem) == false)
		return false;
	if (physicsSystem.Init(game, gameConfig) == false)
		return false;
	if (bulletSystem.Init(game, gameConfig) == false)
		return false;
	if (enemySystem.Init(game, gameConfig, eventPusher) == false)
		return false;

	return true;
}

bool Application::GameLoop()
{
	// compute delta time and pass to the ECS system
	static auto start = std::chrono::steady_clock::now();
	double elapsed = std::chrono::duration<double>(
		std::chrono::steady_clock::now() - start).count();
	start = std::chrono::steady_clock::now();
	// let the ECS system run
	return game->progress(static_cast<float>(elapsed)); 
}
