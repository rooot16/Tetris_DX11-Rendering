#include "HUDLogic.h"
#include "../Entities/Prefabs.h"
#include <random>

void Tetris::HUDLogic::Init(
	std::shared_ptr<flecs::world> _game, 
	std::weak_ptr<const GameConfig> _gameConfig,
	LevelLogic* _levelLogic, 
	D3D11RendererLogic* _rendererLogic,
	PlayerLogic* _playerLogic,
	GW::INPUT::GInput _immediateInput, 
	GW::INPUT::GBufferedInput _bufferedInput,
	GW::INPUT::GController _controllerInput,
	GW::SYSTEM::GWindow _window,
	GW::GRAPHICS::GDirectX11Surface _d3d)
{
	game = _game;
	gameConfig = _gameConfig;
	levelLogic = _levelLogic;
	rendererLogic = _rendererLogic;
	playerLogic = _playerLogic;
	window = _window;
	d3d = _d3d;

	immediateInput = _immediateInput;
	bufferedInput = _bufferedInput;
	controllerInput = _controllerInput;

	pressEvents.Create(32);
	bufferedInput.Register(pressEvents);
	controllerInput.Register(pressEvents);

	iniFile.load("../HighScore.ini");
	if (iniFile.size() > 0)
	{
		highScore = iniFile["HighScore"]["Score"].as<int>();
	}

	flecs::entity et1;
	RetreivePrefab("GameHUD", et1);
	game->entity("GameHUD").is_a(et1);
	//game->entity("GameHUD").add<Show>();

	RetreivePrefab("PauseHUD", et1);
	game->entity("PauseHUD").is_a(et1);

	RetreivePrefab("LoseHUD", et1);
	game->entity("LoseHUD").is_a(et1);

	RetreivePrefab("MainMenuHUD", et1);
	game->entity("MainMenuHUD").is_a(et1);

	RetreivePrefab("CreditHUD", et1);
	game->entity("CreditHUD").is_a(et1);

	RetreivePrefab("LogoHUD", et1);
	game->entity("LogoHUD").is_a(et1);
	game->entity("LogoHUD").add<Show>();

	game->system<>("HUD Input System")
		.iter([this](flecs::iter it)
			{
				ProcessInputEvents(it.world());
			});

	game->system<>("Credit System")
		.iter([this](flecs::iter it)
			{
				float y = game->entity("CreditHUD").get_mut<HUD>()->sprites["Credits"].GetPosition().y;
				deltaTime = game->time() - lastTime;
				lastTime = game->time();
				y += deltaTime * 0.4f;
				game->entity("CreditHUD").get_mut<HUD>()->sprites["Credits"].SetPosition({ 0, y });
				if (y >= 2)
				{
					BackToMainMenu();
				}
			});
	
	game->system<>("Dummy Block Create System")
		.iter([this](flecs::iter it)
			{
				deltaTime = game->time() - lastTime;
				lastTime = game->time();
				dummyBlockTimer += deltaTime;
				if (dummyBlockTimer > 0.8f)
				{
					dummyBlockTimer = 0;
					flecs::entity et1;
					if (RetreivePrefab("DummyBlock", et1))
					{
						std::random_device rd;
						std::mt19937 gen(rd());
						std::uniform_real_distribution<float> x_range(-40.0f, 40.0f);
						std::uniform_real_distribution<float> y_range(-30.0f, 30.0f);
						std::uniform_real_distribution<float> z_range(-10, 7);
						std::uniform_real_distribution<float> speedMultiplier(0.5f, 5.0f);
						std::uniform_real_distribution<float> offsetRange(-20.0f, 20.0f);
						std::uniform_real_distribution<float> materialRange(0, 1);
						std::uniform_real_distribution<float> torqueRange(-1, 1);
						std::uniform_real_distribution<float> randomRange(0, 10);

						float x = x_range(gen);
						float y = y_range(gen);
						float z = z_range(gen);
						float speed = speedMultiplier(gen);
						float offset = offsetRange(gen);
						float r = materialRange(gen);
						float g = materialRange(gen);
						float b = materialRange(gen);
						GW::MATH2D::GVECTOR2F velocity{ 0 - x + offset, 0 - y + offset };
						GW::MATH2D::GVector2D::Normalize2F(velocity, velocity);
						velocity.x *= speed;
						velocity.y *= speed;
						GW::MATH::GVECTORF torque{ torqueRange(gen), torqueRange(gen), torqueRange(gen) };

						GW::MATH::GMATRIXF orientation = GW::MATH::GIdentityMatrixF;

						if (randomRange(gen) <= 1.0f)
						{
							RetreivePrefab("DummyTNT", et1);
						}
						et1.set<Position>({ x, y, z })
							.set<Velocity>({ velocity })
							.set<Material>({ r,g,b })
							.set<Torque>({ torque })
							.set<Orientation>({ orientation });

							
						game->entity().is_a(et1);
					}
				}
			});
	game->system<DummyBlock>("Dummy Block Control System")
		.each([this](flecs::entity e, DummyBlock& block)
			{
				if (e.get<Position>()->value.x > 50 || e.get<Position>()->value.x < -50 || e.get<Position>()->value.y > 50 || e.get<Position>()->value.y < -50)
				{
					e.destruct();
				}
			});

	game->system<HUD>("Game HUD System")
		.each([this](flecs::entity e, HUD& hud)
			{
				if (!levelLogic->GetBoard())
				{
					return;
				}
				if (std::strcmp(hud.name.c_str(), "GameHUD") == 0)
				{
					int currScore = (int)round(levelLogic->GetBoard()->score.value);
					if (levelLogic->GetBoard()->GetGameLost())
					{
						game->entity("PauseHUD").remove<Show>();
						if (!game->entity("LoseHUD").has<Show>())
						{
							game->entity("LoseHUD").add<Show>();
							game->entity("Level System").disable();
							game->entity("Player System").disable();


							std::shared_ptr<const GameConfig> readCfg = gameConfig.lock();

							

							if (iniFile.size() > 0)
							{
								int score = (int)round(levelLogic->GetBoard()->score.value);
								if (score > iniFile["HighScore"]["Score"].as<int>())
								{
									iniFile["HighScore"]["Score"] = score;
									iniFile.save("../HighScore.ini");
								}
							}
							else
							{
								iniFile["HighScore"]["Score"] = std::to_string(currScore);
								iniFile.save("../HighScore.ini");
							}
							highScore = iniFile["HighScore"]["Score"].as<int>();
						}
					}
					if (std::strcmp(levelLogic->GetBoard()->GetHeldPieceType().c_str(), "Default") != 0)
					{
						hud.sprites["NextPiece"].SetTextureIndex(levelLogic->GetBoard()->GetHeldPieceType());
					}
					else
					{
						hud.sprites["NextPiece"].SetTextureIndex("");
					}

					if (iniFile["HighScore"]["Score"].as<int>() < currScore)
					{
						highScore = currScore;
						iniFile["HighScore"]["Score"] = currScore;
						iniFile.save("../HighScore.ini");
					}

					hud.dynamicTexts["SCORE"].SetText(std::to_string(currScore));
					hud.dynamicTexts["HIGH SCORE"].SetText(std::to_string(highScore));
					hud.dynamicTexts["LEVEL"].SetText(std::to_string((int)round(levelLogic->GetBoard()->GetLevel())));
					std::string minute = levelLogic->GetTimer().y < 10 ? "0" + std::to_string((int)round(levelLogic->GetTimer().y)) : std::to_string((int)round(levelLogic->GetTimer().y));
					std::string second = levelLogic->GetTimer().x < 10 ? "0" + std::to_string((int)round(levelLogic->GetTimer().x)) : std::to_string((int)round(levelLogic->GetTimer().x));
					hud.dynamicTexts["TIME"].SetText(minute + " : " + second);

					std::string* temp = levelLogic->GetBoard()->GetBagPieces();
					std::vector<std::string> tempVector;

					for (int i = 0; i < 7; i++)
					{
						tempVector.push_back(temp[i]);
					}

					hud.sprites["NextPiece_0"].SetTextureIndex(temp[0]);
					hud.sprites["NextPiece_1"].SetTextureIndex(temp[1]);
					hud.sprites["NextPiece_2"].SetTextureIndex(temp[2]);
					hud.sprites["NextPiece_3"].SetTextureIndex(temp[3]);
					hud.sprites["NextPiece_4"].SetTextureIndex(temp[4]);
					hud.sprites["NextPiece_5"].SetTextureIndex(temp[5]);
					hud.sprites["NextPiece_6"].SetTextureIndex(temp[6]);
					delete[] temp;
				}
				if (std::strcmp(hud.name.c_str(), "PauseHUD") == 0)
				{
					
				}
			});

	game->system<>("Logo System")
		.iter([this](flecs::iter it)
			{
				deltaTime = game->time() - lastTime;
				lastTime = game->time();
				logoTimer += deltaTime;

				if (logoTimer <= logoTime / 2)
				{
					for (auto& sprite : game->entity("LogoHUD").get_mut<HUD>()->sprites)
					{
						float num = (logoTime / 4);
						float num2 = 1 / num;
						float num3 = (logoTimer - num) * num2;
						float x = -(powf(num3, 4)) + 1;
						//float alpha = sinf(G_DEGREE_TO_RADIAN_F(logoTimer * (360 / (logoTime / 2))));
						sprite.second.SetAlpha(x);
					}
				}
				else
				{
					for (auto& text : game->entity("LogoHUD").get_mut<HUD>()->staticTexts)
					{
						float num = (logoTime / 4);
						float num2 = 1 / num;
						float num3 = ((logoTimer - logoTime / 2) - num) * num2;
						float x = -(powf(num3, 4)) + 1;
						text.second.SetAlpha(x);
					}
				}
				

				if (logoTimer >= logoTime)
				{
					game->entity("MainMenuHUD").add<Show>();

					rendererLogic->Render = true;
					pressEvents.Clear();
					game->entity("HUD Input System").enable();
					game->entity("Game HUD System").enable();
					game->entity("Dummy Block Create System").enable();
					game->entity("Dummy Block Control System").enable();

					game->entity("LogoHUD").destruct();
					game->entity("Logo System").disable();

					flecs::entity bg;
					RetreivePrefab("BG", bg);
					bg.set<Position>({ 0,0, 10 });

					game->entity("BG").is_a(bg);
					//rendererLogic->isPerspective = true;
					rendererLogic->UpdatePerspectiveRatio();
				}
			});

		//disable all system during logo phase
		
		rendererLogic->Render = false;
		game->entity("HUD Input System").disable();
		game->entity("Game HUD System").disable();
		game->entity("Level System").disable();
		game->entity("Player System").disable();
		game->entity("Dummy Block Create System").disable();
		game->entity("Dummy Block Control System").disable();
		game->entity("Credit System").disable();
}

void Tetris::HUDLogic::Activate(bool runSystem)
{
	if (runSystem)
	{
		game->entity("Game HUD System").enable();
	}
	else
	{
		game->entity("Game HUD System").disable();
	}
}

void Tetris::HUDLogic::Shutdown()
{
	game->entity("Game HUD System").destruct();
	game->entity("HUD Input System").destruct();
	game->entity("Logo System").destruct();
	game->entity("Credit System").destruct();
	game->entity("GameHUD").remove<Show>();
	game->entity("PauseHUD").remove<Show>();
	game->entity("LoseHUD").remove<Show>();
	game->entity("LogoHUD").remove<Show>();
	game->entity("CreditHUD").remove<Show>();
	game->entity("MainMenuHUD").remove<Show>();
	game.reset(); 
}

void Tetris::HUDLogic::ProcessInputEvents(flecs::world& stage)
{
	
	GW::GEvent event;
	while (+pressEvents.Pop(event))
	{

		GW::INPUT::GController::Events controller;
		GW::INPUT::GController::EVENT_DATA c_data;
		GW::INPUT::GBufferedInput::Events keyboard;
		GW::INPUT::GBufferedInput::EVENT_DATA k_data;
		// these will only happen when needed
		if (+event.Read(keyboard, k_data))
		{
			if (keyboard == GW::INPUT::GBufferedInput::Events::KEYPRESSED)
			{
				if (k_data.data == G_KEY_ESCAPE)
				{
					if (stage.entity("PauseHUD").has<Show>())
					{
						ResetPauseHUD();
					}
					else if (stage.entity("CreditHUD").has<Show>())
					{
						BackToMainMenu();
					}
					else if(!stage.entity("MainMenuHUD").has<Show>())
					{
						stage.entity("PauseHUD").add<Show>();
						stage.entity("Level System").disable();
						stage.entity("Player System").disable();
					}
				}
				if (k_data.data == G_KEY_NUMPAD_2 || k_data.data == G_KEY_NUMPAD_8)
				{
					if (stage.entity("PauseHUD").has<Show>())
					{
						ProcessChoose(stage, stage.entity("PauseHUD"), k_data);
					}
					if (stage.entity("LoseHUD").has<Show>())
					{
						ProcessChoose(stage, stage.entity("LoseHUD"), k_data);
					}
					if (stage.entity("MainMenuHUD").has<Show>())
					{
						ProcessChoose(stage, stage.entity("MainMenuHUD"), k_data);
					}
				}
				if (k_data.data == G_KEY_ENTER)
				{
					//pause hud selection-------------------------------------------
					if (stage.entity("PauseHUD").has<Show>())
					{
						int index = stage.entity("PauseHUD").get<HUD>()->currentButtonIndex;
						switch (index)
						{
						case 0:
							ResetPauseHUD();
							break;
						case 1:
							ResetPauseHUD();
							Restart();
							break;
						case 2:
							ChangeScreenStyle();
							break;
						case 3:
							BackToMainMenu();
							break;


						default:
							break;
						}
					}
					//lose hud selection-------------------------------------------
					if (stage.entity("LoseHUD").has<Show>())
					{
						int index = stage.entity("LoseHUD").get<HUD>()->currentButtonIndex;
						switch (index)
						{
						case 0:
							stage.entity("LoseHUD").remove<Show>();
							Restart();
							break;
						case 1:
							BackToMainMenu();
							break;

						default:
							break;
						}
					}
					//Main Menu hud selection---------------------------------------
					if (stage.entity("MainMenuHUD").has<Show>())
					{
						int index = stage.entity("MainMenuHUD").get<HUD>()->currentButtonIndex;
						std::shared_ptr<const GameConfig> readCfg = gameConfig.lock();
						int row = (*readCfg).at("Board").at("row").as<int>();
						int col = (*readCfg).at("Board").at("col").as<int>();
						switch (index)
						{
						case 0:
							game->entity("Level System").enable();
							game->entity("Player System").enable();
							game->entity("Dummy Block Create System").disable();
							game->entity("Dummy Block Control System").disable();
							game->entity("GameHUD").add<Show>();

							game->entity("MainMenuHUD").remove<Show>();
							game->entity("MainMenuHUD").destruct();
							game->entity("BG").destruct();

							game->each([](flecs::entity e, DummyBlock& n)
								{
									e.destruct();
								});

							//rendererLogic->isPerspective = false;
							levelLogic->ClearBoard();
							levelLogic->InitBoard(row, col);
							rendererLogic->UpdateBoard();
							rendererLogic->UpdatePerspectiveRatio();
							playerLogic->GetCache()->Clear();
							break;
						case 1:
							ChangeScreenStyle();
							break;
						case 2://Credit Scene
							game->entity("Dummy Block Create System").disable();
							game->entity("Dummy Block Control System").disable();
							game->entity("MainMenuHUD").remove<Show>();
							game->entity("MainMenuHUD").destruct();
							game->entity("BG").destruct();

							game->entity("CreditHUD").add<Show>();
							game->entity("Credit System").enable();
							game->entity("CreditHUD").get_mut<HUD>()->sprites["Credits"].SetPosition({ 0, -2 });
							lastTime = game->time();

							game->each([](flecs::entity e, DummyBlock& n)
								{
									e.destruct();
								});
							break;
						case 3:
							GW::SYSTEM::UNIVERSAL_WINDOW_HANDLE win;
							window.GetWindowHandle(win);
							SendMessage((HWND)win.window, WM_SYSCOMMAND, SC_CLOSE, 0);
							break;
						default:
							break;
						}
					}
				}
			}
		}
	}
}

void Tetris::HUDLogic::ResetPauseHUD()
{
	game->entity("PauseHUD").remove<Show>();
	game->entity("PauseHUD").get_mut<HUD>()->currentButtonIndex = -1;
	for (auto& sprite : game->entity("PauseHUD").get_mut<HUD>()->sprites)
	{
		sprite.second.SetScale(1, 1);
	}
	game->entity("Level System").enable();
	game->entity("Player System").enable();
	playerLogic->GetCache()->Clear();
}

void Tetris::HUDLogic::ResetLoseHUD()
{
	game->entity("LoseHUD").get_mut<HUD>()->currentButtonIndex = -1;
	for (auto& sprite : game->entity("LoseHUD").get_mut<HUD>()->sprites)
	{
		sprite.second.SetScale(1, 1);
	}
}

void Tetris::HUDLogic::Restart()
{
	std::shared_ptr<const GameConfig> readCfg = gameConfig.lock();
	int row = (*readCfg).at("Board").at("row").as<int>();
	int col = (*readCfg).at("Board").at("col").as<int>();
	game->entity("Level System").enable();
	game->entity("Player System").enable();

	levelLogic->ClearBoard();
	levelLogic->InitBoard(row, col);
	rendererLogic->UpdateBoard();
	rendererLogic->UpdatePerspectiveRatio();
	playerLogic->GetCache()->Clear();
	ResetLoseHUD();
}

void Tetris::HUDLogic::ProcessChoose(flecs::world& stage, flecs::entity& entity, GW::INPUT::GBufferedInput::EVENT_DATA k_data)
{
	int res = 0;
	if (k_data.data == G_KEY_NUMPAD_2)
	{
		res = 1;
	}
	else
	{
		res = -1;
	}

	int index = entity.get<HUD>()->currentButtonIndex;
	int lastIndex = index < 0 ? 0 : index;
	index = std::clamp(index + res, 0, (int)entity.get<HUD>()->buttons.size() - 1);
	entity.get_mut<HUD>()->currentButtonIndex = index;

	entity.get_mut<HUD>()->sprites[entity.get<HUD>()->buttons[lastIndex].sprite].SetScale(1.0f, 1.0f);
	entity.get_mut<HUD>()->sprites[entity.get<HUD>()->buttons[index].sprite].SetScale(1.2f, 1.2f);
}

void Tetris::HUDLogic::BackToLogo()
{
	ResetPauseHUD();
	ResetLoseHUD();
	rendererLogic->Render = false;
	game->entity("HUD Input System").disable();
	game->entity("Game HUD System").disable();
	game->entity("Level System").disable();
	game->entity("Player System").disable();
	game->entity("Credit System").disable();

	game->entity("GameHUD").remove<Show>();
	game->entity("PauseHUD").remove<Show>();
	game->entity("LoseHUD").remove<Show>();
	//game->entity("LogoHUD").remove<Show>();

	game->entity("Logo System").enable();
	game->entity("LogoHUD").add<Show>();

	flecs::entity et1;
	RetreivePrefab("LogoHUD", et1);
	game->entity("LogoHUD").is_a(et1);
	game->entity("LogoHUD").add<Show>();
	logoTimer = 0;

	if (levelLogic->GetBoard() != nullptr)
	{
		levelLogic->ClearBoard();
		rendererLogic->UpdateBoard();
	}

	lastTime = game->time();
}

void Tetris::HUDLogic::BackToMainMenu()
{
	ResetPauseHUD();
	ResetLoseHUD();
	game->entity("Level System").disable();
	game->entity("Player System").disable();
	game->entity("Credit System").disable();


	game->entity("Dummy Block Create System").enable();
	game->entity("Dummy Block Control System").enable();

	game->entity("GameHUD").remove<Show>();
	game->entity("PauseHUD").remove<Show>();
	game->entity("LoseHUD").remove<Show>();
	game->entity("CreditHUD").remove<Show>();

	flecs::entity et1;
	RetreivePrefab("MainMenuHUD", et1);
	game->entity("MainMenuHUD").is_a(et1);
	game->entity("MainMenuHUD").add<Show>();

	flecs::entity bg;
	RetreivePrefab("BG", bg);
	bg.set<Position>({ 0,0, 10 });
	game->entity("BG").is_a(bg);

	//rendererLogic->isPerspective = true;

	game->each([](flecs::entity e, Name& n)
		{
			if (n.name == "Block" || n.name == "Wall")
			{
				e.destruct();
			}
		});

	if (levelLogic->GetBoard() != nullptr)
	{
		levelLogic->ClearBoard();
		rendererLogic->UpdateBoard();
	}

	rendererLogic->UpdatePerspectiveRatio();
}

void Tetris::HUDLogic::ChangeScreenStyle()
{
	if (rendererLogic->WindowStyle == 0)
	{
		window.GetWidth(windowWidth);
		window.GetHeight(windowHeight);
		window.GetX(windowX);
		window.GetY(windowY);
		window.ChangeWindowStyle(GW::SYSTEM::GWindowStyle::FULLSCREENBORDERLESS);
		rendererLogic->WindowStyle = 1;
	}
	else
	{
		window.ChangeWindowStyle(GW::SYSTEM::GWindowStyle::WINDOWEDBORDERED);
		window.ResizeWindow(windowWidth, windowHeight);
		window.MoveWindow(windowX, windowY);
		rendererLogic->WindowStyle = 0;
	}
}