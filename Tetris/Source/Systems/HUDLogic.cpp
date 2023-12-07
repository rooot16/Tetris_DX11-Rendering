#include "HUDLogic.h"
#include "../Entities/Prefabs.h"

void ESG::HUDLogic::Init(std::shared_ptr<flecs::world> _game, LevelLogic* _levelLogic)
{
	game = _game;
	levelLogic = _levelLogic;

	flecs::entity et1;
	RetreivePrefab("GameHUD", et1);
	game->entity().is_a(et1);
	
	game->system<HUD>("Game HUD System")
		.each([this](flecs::entity e, HUD& hud)
			{
				hud.sprites["NextPiece"].SetTextureIndex(levelLogic->GetBoard()->GetHeldPieceType());
				hud.dynamicTexts["SCORE"].SetText(std::to_string((int)round(levelLogic->GetBoard()->score.value)));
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
}
