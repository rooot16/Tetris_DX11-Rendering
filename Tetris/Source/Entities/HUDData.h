#pragma once
#ifndef HUDDATA_H
#define HUDDATA_H

#include "../GameConfig.h"
#include <DDSTextureLoader.h>
#include "../Components/Visuals.h"
#define TEXTURES_PATH "../Textures/"
#define XML_PATH "../xml/"

namespace ESG
{

	class HUDData
	{
	private:

		HUD gameHUD;
		HUD pauseHUD;
		HUD loseHUD;
		HUD logoHUD;
		HUD creditHUD;
		HUD mainMenuHUD;

		// font object used for rendering text
		Font consolas32;
		

		//Game HUD
		Text scoreTextStatic;
		Text highScoreTextStatic;
		Text nextTextStatic;
		Text bagTextStatic;
		Text levelTextStatic;
		Text timerTextStatic;
		Text scoreTextDynamic;
		Text highScoreTextDynamic;
		Text levelTextDynamic;
		Text timerTextDynamic;
		
		//Pause Menu
		Text resumeTextStatic;
		Text pauseRestartTextStatic;
		Text mainMenuTextStatic;
		Text screenTypeTextStatic;

		//Lose Menu
		Text restartTextStatic;
		Text youLoseTextStatic;

		//Main Menu
		Text titleTextStatic;
		Text startTextStatic;
		Text creditTextStatic;
		Text quitTextStatic;

		//Logos
		Text teamName;

		

		std::vector<Sprite>	LoadHudFromXML(std::string filepath);
		void LoadGameHUD();
		void LoadPauseHUD();
		void LoadLoseHUD();
		void LoadMainMenuHUD();
		void LoadLogoHUD();
		void LoadCreditHUD();

		int widthConstant = 800, heightConstant = 450;
	public:
		// Load required entities and/or prefabs into the ECS 
		void Load(std::shared_ptr<flecs::world> _game, std::weak_ptr<const GameConfig> _gameConfig);
		// Unload the entities/prefabs from the ECS
		//void Unload(std::shared_ptr<flecs::world> _game);
	};
}


#endif // HUDDATA_H




