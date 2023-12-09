#include "HUDLogic.h"
#include "../Entities/Prefabs.h"

void ESG::HUDLogic::Init(
	std::shared_ptr<flecs::world> _game, 
	std::weak_ptr<const GameConfig> _gameConfig,
	LevelLogic* _levelLogic, 
	D3D11RendererLogic* _rendererLogic,
	PlayerLogic* _playerLogic,
	GW::INPUT::GInput _immediateInput, 
	GW::INPUT::GBufferedInput _bufferedInput,
	GW::INPUT::GController _controllerInput)
{
	game = _game;
	gameConfig = _gameConfig;
	levelLogic = _levelLogic;
	rendererLogic = _rendererLogic;
	playerLogic = _playerLogic;

	immediateInput = _immediateInput;
	bufferedInput = _bufferedInput;
	controllerInput = _controllerInput;

	pressEvents.Create(32);
	bufferedInput.Register(pressEvents);
	controllerInput.Register(pressEvents);

	flecs::entity et1;
	RetreivePrefab("GameHUD", et1);
	game->entity("GameHUD").is_a(et1);
	game->entity("GameHUD").add<Show>();

	RetreivePrefab("PauseHUD", et1);
	game->entity("PauseHUD").is_a(et1);

	RetreivePrefab("LoseHUD", et1);
	game->entity("LoseHUD").is_a(et1);

	game->system<>("HUD Input System")
		.iter([this](flecs::iter it)
			{
				ProcessInputEvents(it.world());
			});
	
	game->system<HUD>("Game HUD System")
		.each([this](flecs::entity e, HUD& hud)
			{
				if (std::strcmp(hud.name.c_str(), "GameHUD") == 0)
				{
					if (levelLogic->GetBoard()->GetGameLost())
					{
						game->entity("PauseHUD").remove<Show>();
						if (!game->entity("LoseHUD").has<Show>())
						{
							game->entity("LoseHUD").add<Show>();
							game->entity("Level System").disable();
							game->entity("Player System").disable();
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
					hud.dynamicTexts["SCORE"].SetText(std::to_string((int)round(levelLogic->GetBoard()->score.value)));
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
}

void ESG::HUDLogic::Activate(bool runSystem)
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

void ESG::HUDLogic::Shutdown()
{
	game->entity("Game HUD System").destruct();
	game->entity("GameHUD").remove<Show>();
	game->entity("PauseHUD").remove<Show>();
	game->entity("LoseHUD").remove<Show>();
	game.reset(); 
}

void ESG::HUDLogic::ProcessInputEvents(flecs::world& stage)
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
					else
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
				}
				if (k_data.data == G_KEY_ENTER)
				{
					//pause hud selection-------------------------------------------

					int index = stage.entity("LoseHUD").get<HUD>()->currentButtonIndex;
					if (stage.entity("PauseHUD").has<Show>())
					{
						int index = stage.entity("PauseHUD").get<HUD>()->currentButtonIndex;
						switch (index)
						{
						case 2:
							std::cout << "Main Menu Pressed" << std::endl;
							break;
						case 1:
							ResetPauseHUD();
							Restart();
							break;
						case 0:
							ResetPauseHUD();
							break;

						default:
							break;
						}
					}
					//lose hud selection-------------------------------------------
					if (stage.entity("LoseHUD").has<Show>())
					{
						switch (index)
						{
						case 0:
							stage.entity("LoseHUD").remove<Show>();
							Restart();
							break;
						case 1:
							std::cout << "Main Menu Pressed" << std::endl;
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

void ESG::HUDLogic::ResetPauseHUD()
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

void ESG::HUDLogic::Restart()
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
	game->entity("LoseHUD").get_mut<HUD>()->currentButtonIndex = -1;
	for (auto& sprite : game->entity("LoseHUD").get_mut<HUD>()->sprites)
	{
		sprite.second.SetScale(1, 1);
	}
}

void ESG::HUDLogic::ProcessChoose(flecs::world& stage, flecs::entity& entity, GW::INPUT::GBufferedInput::EVENT_DATA k_data)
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
	//int index = entity.get<HUD>()->currentButtonIndex;
	//index = std::clamp(index + res, 0, (int)entity.get<HUD>()->buttons.size() - 1);
	////index = index + res >= stage.entity("PauseHUD").get<HUD>()->buttons.size() ? 0 : index + res;
	//entity.get_mut<HUD>()->currentButtonIndex = index;
	//for (auto& sprite : entity.get_mut<HUD>()->sprites)
	//{
	//	if (std::strcmp(sprite.second.GetName().c_str(),
	//		entity.get<HUD>()->buttons[index].sprite.c_str()) == 0)
	//	{
	//		sprite.second.SetScale(1.2f, 1.2f);
	//	}
	//	else
	//	{
	//		sprite.second.SetScale(1.0f, 1.0f);
	//	}
	//}


	int index = entity.get<HUD>()->currentButtonIndex;
	int lastIndex = index < 0 ? 0 : index;
	index = std::clamp(index + res, 0, (int)entity.get<HUD>()->buttons.size() - 1);
	//index = index + res >= stage.entity("PauseHUD").get<HUD>()->buttons.size() ? 0 : index + res;
	entity.get_mut<HUD>()->currentButtonIndex = index;

	entity.get_mut<HUD>()->sprites[entity.get<HUD>()->buttons[lastIndex].sprite].SetScale(1.0f, 1.0f);
	entity.get_mut<HUD>()->sprites[entity.get<HUD>()->buttons[index].sprite].SetScale(1.2f, 1.2f);
}