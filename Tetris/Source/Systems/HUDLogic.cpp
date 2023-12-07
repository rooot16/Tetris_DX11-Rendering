#include "HUDLogic.h"
#include "../Entities/Prefabs.h"

void ESG::HUDLogic::Init(
	std::shared_ptr<flecs::world> _game, 
	LevelLogic* _levelLogic, 
	GW::INPUT::GInput _immediateInput, 
	GW::INPUT::GBufferedInput _bufferedInput,
	GW::INPUT::GController _controllerInput)
{
	game = _game;
	levelLogic = _levelLogic;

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
					hud.sprites["NextPiece"].SetTextureIndex(levelLogic->GetBoard()->GetHeldPieceType());
					hud.dynamicTexts["SCORE"].SetText(std::to_string((int)round(levelLogic->GetBoard()->score.value)));

					//std::vector<std::string> pieces;
					//int n = sizeof(levelLogic->GetBoard()->GetBagPieces()) / sizeof(std::string);
					//std::copy(levelLogic->GetBoard()->GetBagPieces(), levelLogic->GetBoard()->GetBagPieces() + n, std::back_inserter(pieces));

					//for (int i = 0; i < pieces.size(); i++)
					//{

					//}
					std::string* temp = levelLogic->GetBoard()->GetBagPieces();
					hud.sprites["NextPiece0"].SetTextureIndex(temp[0]);
					hud.sprites["NextPiece1"].SetTextureIndex(temp[1]);
					hud.sprites["NextPiece2"].SetTextureIndex(temp[2]);
					hud.sprites["NextPiece3"].SetTextureIndex(temp[3]);
					hud.sprites["NextPiece4"].SetTextureIndex(temp[4]);
					hud.sprites["NextPiece5"].SetTextureIndex(temp[5]);
					hud.sprites["NextPiece6"].SetTextureIndex(temp[6]);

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
						stage.entity("PauseHUD").remove<Show>();
						stage.entity("PauseHUD").get_mut<HUD>()->currentButtonIndex = -1;
						for (auto& sprite : stage.entity("PauseHUD").get_mut<HUD>()->sprites)
						{
							sprite.second.SetScale(1, 1);
						}
					}
					else
					{
						stage.entity("PauseHUD").add<Show>();
					}
				}
				if (k_data.data == G_KEY_NUMPAD_2 || k_data.data == G_KEY_NUMPAD_8)
				{
					if (stage.entity("PauseHUD").has<Show>())
					{
						int res = 0;
						if (k_data.data == G_KEY_NUMPAD_2)
						{
							res = -1;
						}
						else
						{
							res = 1;
						}
						int index = stage.entity("PauseHUD").get<HUD>()->currentButtonIndex;
						index = std::clamp(index + res, 0, (int)stage.entity("PauseHUD").get<HUD>()->buttons.size() - 1);
						//index = index + res >= stage.entity("PauseHUD").get<HUD>()->buttons.size() ? 0 : index + res;
						stage.entity("PauseHUD").get_mut<HUD>()->currentButtonIndex = index;
						for (auto& sprite : stage.entity("PauseHUD").get_mut<HUD>()->sprites)
						{
							if (std::strcmp(sprite.second.GetName().c_str(), 
								stage.entity("PauseHUD").get<HUD>()->buttons[index].sprite.c_str()))
							{
								sprite.second.SetScale(1.2f, 1.2f);
							}
							else
							{
								sprite.second.SetScale(1.0f, 1.0f);
							}
						}
					}
				}
				if (k_data.data == G_KEY_ENTER)
				{
					if (stage.entity("PauseHUD").has<Show>())
					{
						int index = stage.entity("PauseHUD").get<HUD>()->currentButtonIndex;
						switch (index)
						{
						case 1:
							stage.entity("PauseHUD").remove<Show>();
							stage.entity("PauseHUD").get_mut<HUD>()->currentButtonIndex = -1;
							for (auto& sprite : stage.entity("PauseHUD").get_mut<HUD>()->sprites)
							{
								sprite.second.SetScale(1, 1);
							}
							break;
						case 0:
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
