#include "HUDData.h"
#include "Prefabs.h"

void Tetris::HUDData::Load(std::shared_ptr<flecs::world> _game, std::weak_ptr<const GameConfig> _gameConfig)
{
	//std::shared_ptr<const GameConfig> readCfg = _gameConfig.lock();
	//screenWidth = (*readCfg).at("Window").at("width").as<int>();
	//screenHeight = (*readCfg).at("Window").at("height").as<int>();

	std::string filepath = XML_PATH;
	filepath += "font_consolas_32.xml";
	bool success = consolas32.LoadFromXML(filepath);

	LoadGameHUD();
	LoadPauseHUD();
	LoadLoseHUD();
	LoadLogoHUD();
	LoadMainMenuHUD();
	LoadCreditHUD();

	auto hudPrefab = _game->prefab()
		.set_override<HUD>(gameHUD);

	auto pausePrefab = _game->prefab()
		.set_override<HUD>(pauseHUD);

	auto losePrefab = _game->prefab()
		.set_override<HUD>(loseHUD);

	auto logoPrefab = _game->prefab()
		.set_override<HUD>(logoHUD);

	auto creditPrefab = _game->prefab()
		.set_override<HUD>(creditHUD);

	auto mainMenuPrefab = _game->prefab()
		.set_override<HUD>(mainMenuHUD);

	// register this prefab by name so other systems can use it
	RegisterPrefab("GameHUD", hudPrefab);
	RegisterPrefab("PauseHUD", pausePrefab);
	RegisterPrefab("LoseHUD", losePrefab);
	RegisterPrefab("LogoHUD", logoPrefab);
	RegisterPrefab("CreditHUD", creditPrefab);
	RegisterPrefab("MainMenuHUD", mainMenuPrefab);
}

void Tetris::HUDData::LoadGameHUD()
{
	std::string filepath = XML_PATH;
	filepath += "hud.xml";
	std::vector<Sprite> xml_items = LoadHudFromXML(filepath);
	// insert the xml items into the hud vector
	for (int i = 0; i < xml_items.size(); i++)
	{
		gameHUD.sprites[xml_items[i].GetName()] = xml_items[i];
	}
	//gameHUD.sprites["BG"].SetColor({ 1.0f, 0.5f, 0.5f });

	//// sorting lambda based on depth of sprites
	//auto sortfunc = [=](const Sprite& a, const Sprite& b)
	//{
	//	return a.GetDepth() > b.GetDepth();
	//};
	//// sort the hud from furthest to closest
	//std::sort(gameHUD.sprites.begin(), gameHUD.sprites.end(), sortfunc);

	Text nextTextStatic = Text();
	nextTextStatic.SetText("HELD");
	nextTextStatic.SetFont(&consolas32);
	nextTextStatic.SetPosition(-0.4f, 0.75f);
	nextTextStatic.SetScale(0.85f, 0.85f);
	nextTextStatic.SetRotation(0.0f);
	nextTextStatic.SetDepth(0.01f);
	nextTextStatic.SetColor({ 0.4f, 0.4f, 0.9f });
	nextTextStatic.Update(widthConstant, heightConstant);
	gameHUD.staticTexts["HELD"] = nextTextStatic;

	Text bagTextStatic = Text();
	bagTextStatic.SetText("BAG");
	bagTextStatic.SetFont(&consolas32);
	bagTextStatic.SetPosition(0.4f, 0.75f);
	bagTextStatic.SetScale(0.85f, 0.85f);
	bagTextStatic.SetRotation(0.0f);
	bagTextStatic.SetDepth(0.01f);
	bagTextStatic.Update(widthConstant, heightConstant);
	bagTextStatic.SetColor({ 0.4f, 0.4f, 0.9f });
	gameHUD.staticTexts["BAG"] = bagTextStatic;

	Text scoreTextStatic = Text();
	scoreTextStatic.SetText("SCORE");
	scoreTextStatic.SetFont(&consolas32);
	scoreTextStatic.SetPosition(-0.4f, 0.2f);
	scoreTextStatic.SetScale(0.85f, 0.85f);
	scoreTextStatic.SetRotation(0.0f);
	scoreTextStatic.SetDepth(0.01f);
	scoreTextStatic.Update(widthConstant, heightConstant);
	scoreTextStatic.SetColor({ 0.4f, 0.4f, 0.9f });
	gameHUD.staticTexts["SCORE"] = scoreTextStatic;

	Text highScoreTextStatic = Text();
	highScoreTextStatic.SetText("HIGH SCORE");
	highScoreTextStatic.SetFont(&consolas32);
	highScoreTextStatic.SetPosition(-0.4f, -0.08f);
	highScoreTextStatic.SetScale(0.75f, 0.75f);
	highScoreTextStatic.SetRotation(0.0f);
	highScoreTextStatic.SetDepth(0.01f);
	highScoreTextStatic.Update(widthConstant, heightConstant);
	highScoreTextStatic.SetColor({ 0.4f, 0.4f, 0.9f });
	gameHUD.staticTexts["HIGH SCORE"] = highScoreTextStatic;

	Text levelTextStatic = Text();
	levelTextStatic.SetText("LEVEL");
	levelTextStatic.SetFont(&consolas32);
	levelTextStatic.SetPosition(-0.4f, -0.4f);
	levelTextStatic.SetScale(0.85f, 0.85f);
	levelTextStatic.SetRotation(0.0f);
	levelTextStatic.SetDepth(0.01f);
	levelTextStatic.Update(widthConstant, heightConstant);
	levelTextStatic.SetColor({ 0.4f, 0.4f, 0.9f });
	gameHUD.staticTexts["LEVEL"] = levelTextStatic;

	Text timerTextStatic = Text();
	timerTextStatic.SetText("TIME");
	timerTextStatic.SetFont(&consolas32);
	timerTextStatic.SetPosition(-0.4f, -0.7f);
	timerTextStatic.SetScale(0.85f, 0.85f);
	timerTextStatic.SetRotation(0.0f);
	timerTextStatic.SetDepth(0.01f);
	timerTextStatic.Update(widthConstant, heightConstant);
	timerTextStatic.SetColor({ 0.4f, 0.4f, 0.9f });
	gameHUD.staticTexts["TIME"] = timerTextStatic;

	//dynamic texts------------------------------------

	Text scoreTextDynamic = Text();
	scoreTextDynamic.SetText("SCORE");
	scoreTextDynamic.SetFont(&consolas32);
	scoreTextDynamic.SetPosition(-0.4f, 0.1f);
	scoreTextDynamic.SetScale(0.75f, 0.75f);
	scoreTextDynamic.SetRotation(0.0f);
	scoreTextDynamic.SetDepth(0.01f);
	scoreTextDynamic.Update(widthConstant, heightConstant);
	gameHUD.dynamicTexts["SCORE"] = scoreTextDynamic;

	Text levelTextDynamic = Text();
	levelTextDynamic.SetText("99999");
	levelTextDynamic.SetFont(&consolas32);
	levelTextDynamic.SetPosition(-0.4f, -0.5f);
	levelTextDynamic.SetScale(0.75f, 0.75f);
	levelTextDynamic.SetRotation(0.0f);
	levelTextDynamic.SetDepth(0.01f);
	levelTextDynamic.Update(widthConstant, heightConstant);
	gameHUD.dynamicTexts["LEVEL"] = levelTextDynamic;

	Text highScoreTextDynamic = Text();
	highScoreTextDynamic.SetText("99999");
	highScoreTextDynamic.SetFont(&consolas32);
	highScoreTextDynamic.SetPosition(-0.4f, -0.2f);
	highScoreTextDynamic.SetScale(0.85f, 0.85f);
	highScoreTextDynamic.SetRotation(0.0f);
	highScoreTextDynamic.SetDepth(0.01f);
	highScoreTextDynamic.Update(widthConstant, heightConstant);
	gameHUD.dynamicTexts["HIGH SCORE"] = highScoreTextDynamic;

	Text timerTextDynamic = Text();
	timerTextDynamic.SetText("999:99");
	timerTextDynamic.SetFont(&consolas32);
	timerTextDynamic.SetPosition(-0.4f, -0.8f);
	timerTextDynamic.SetScale(0.75f, 0.75f);
	timerTextDynamic.SetRotation(0.0f);
	timerTextDynamic.SetDepth(0.01f);
	timerTextDynamic.Update(widthConstant, heightConstant);
	gameHUD.dynamicTexts["TIME"] = timerTextDynamic;

	gameHUD.name = std::string("GameHUD");
}

void Tetris::HUDData::LoadPauseHUD()
{
	std::string filepath = XML_PATH;
	filepath += "pauseHud.xml";
	std::vector<Sprite> xml_items = LoadHudFromXML(filepath);
	// insert the xml items into the hud vector
	for (int i = 0; i < xml_items.size(); i++)
	{
		pauseHUD.sprites[xml_items[i].GetName()] = xml_items[i];
	}

	Text resumeTextStatic = Text();
	resumeTextStatic.SetText("RESUME");
	resumeTextStatic.SetFont(&consolas32);
	resumeTextStatic.SetPosition(0.01f, 0.11f);
	resumeTextStatic.SetScale(0.75f, 0.75f);
	resumeTextStatic.SetRotation(0.0f);
	resumeTextStatic.SetDepth(0.0004f);
	resumeTextStatic.Update(widthConstant, heightConstant);
	pauseHUD.staticTexts["RESUME"] = resumeTextStatic;

	Text pauseRestartTextStatic = Text();
	pauseRestartTextStatic.SetText("RESTART");
	pauseRestartTextStatic.SetFont(&consolas32);
	pauseRestartTextStatic.SetPosition(0.01f, -0.09f);
	pauseRestartTextStatic.SetScale(0.75f, 0.75f);
	pauseRestartTextStatic.SetRotation(0.0f);
	pauseRestartTextStatic.SetDepth(0.0004f);
	pauseRestartTextStatic.Update(widthConstant, heightConstant);
	pauseHUD.staticTexts["RESTART"] = pauseRestartTextStatic;

	Text screenTypeTextStatic = Text();
	screenTypeTextStatic.SetText("FULL SCREEN");
	screenTypeTextStatic.SetFont(&consolas32);
	screenTypeTextStatic.SetPosition(0.01f, -0.29f);
	screenTypeTextStatic.SetScale(0.73f, 0.73f);
	screenTypeTextStatic.SetRotation(0.0f);
	screenTypeTextStatic.SetDepth(0.0004f);
	screenTypeTextStatic.Update(widthConstant, heightConstant);
	pauseHUD.staticTexts["Full Screen"] = screenTypeTextStatic;

	Text mainMenuTextStatic = Text();
	mainMenuTextStatic.SetText("Main Menu");
	mainMenuTextStatic.SetFont(&consolas32);
	mainMenuTextStatic.SetPosition(0.01f, -0.49f);
	mainMenuTextStatic.SetScale(0.75f, 0.75f);
	mainMenuTextStatic.SetRotation(0.0f);
	mainMenuTextStatic.SetDepth(0.0004f);
	mainMenuTextStatic.Update(widthConstant, heightConstant);
	pauseHUD.staticTexts["Main Menu"] = mainMenuTextStatic;

	pauseHUD.buttons.push_back({ "ButtonResume", "RESUME" });
	pauseHUD.buttons.push_back({ "ButtonRestart", "RESTART" });
	pauseHUD.buttons.push_back({ "ButtonScreenType", "Full Screen" });
	pauseHUD.buttons.push_back({ "ButtonMainMenu", "Main Menu" });

	pauseHUD.name = std::string("PauseHUD");
}

void Tetris::HUDData::LoadLoseHUD()
{
	std::string filepath = XML_PATH;
	filepath += "loseHud.xml";
	std::vector<Sprite> xml_items = LoadHudFromXML(filepath);
	// insert the xml items into the hud vector
	for (int i = 0; i < xml_items.size(); i++)
	{
		loseHUD.sprites[xml_items[i].GetName()] = xml_items[i];
	}

	Text restartTextStatic = Text();
	restartTextStatic.SetText("Restart");
	restartTextStatic.SetFont(&consolas32);
	restartTextStatic.SetPosition(0.01f, 0.01f);
	restartTextStatic.SetScale(0.75f, 0.75f);
	restartTextStatic.SetRotation(0.0f);
	restartTextStatic.SetDepth(0.0004f);
	restartTextStatic.Update(widthConstant, heightConstant);
	loseHUD.staticTexts["Restart"] = restartTextStatic;

	Text mainMenuTextStatic = Text();
	mainMenuTextStatic.SetText("Main Menu");
	mainMenuTextStatic.SetFont(&consolas32);
	mainMenuTextStatic.SetPosition(0.01f, -0.19f);
	mainMenuTextStatic.SetScale(0.75f, 0.75f);
	mainMenuTextStatic.SetRotation(0.0f);
	mainMenuTextStatic.SetDepth(0.0004f);
	mainMenuTextStatic.Update(widthConstant, heightConstant);
	loseHUD.staticTexts["Main Menu"] = mainMenuTextStatic;

	Text youLoseTextStatic = Text();
	youLoseTextStatic.SetText("YOU LOSE!");
	youLoseTextStatic.SetFont(&consolas32);
	youLoseTextStatic.SetPosition(0.0f, 0.5f);
	youLoseTextStatic.SetScale(1.75f, 1.75f);
	youLoseTextStatic.SetRotation(0.0f);
	youLoseTextStatic.SetDepth(0.0004f);
	youLoseTextStatic.Update(widthConstant, heightConstant);
	loseHUD.staticTexts["YOU LOSE!"] = youLoseTextStatic;

	loseHUD.buttons.push_back({ "ButtonRestart", "RESTART" });
	loseHUD.buttons.push_back({ "ButtonMainMenu", "Main Menu" });

	loseHUD.name = std::string("LoseHUD");
}

void Tetris::HUDData::LoadMainMenuHUD()
{
	std::string filepath = XML_PATH;
	filepath += "mainMenuHud.xml";
	std::vector<Sprite> xml_items = LoadHudFromXML(filepath);
	// insert the xml items into the hud vector
	for (int i = 0; i < xml_items.size(); i++)
	{
		mainMenuHUD.sprites[xml_items[i].GetName()] = xml_items[i];
	}

	Text titleTextStatic = Text();
	titleTextStatic.SetText("BLOCK TOPIA");
	titleTextStatic.SetFont(&consolas32);
	titleTextStatic.SetPosition(0.01f, 0.41f);
	titleTextStatic.SetScale(1.75f, 1.75f);
	titleTextStatic.SetRotation(0.0f);
	titleTextStatic.SetDepth(0.0004f);
	titleTextStatic.SetColor({ 0.75, 0.25, 0.25 });
	titleTextStatic.Update(widthConstant, heightConstant);
	mainMenuHUD.staticTexts["Title"] = titleTextStatic;

	Text startTextStatic = Text();
	startTextStatic.SetText("START");
	startTextStatic.SetFont(&consolas32);
	startTextStatic.SetPosition(0.01f, 0.11f);
	startTextStatic.SetScale(0.75f, 0.75f);
	startTextStatic.SetRotation(0.0f);
	startTextStatic.SetDepth(0.0004f);
	startTextStatic.Update(widthConstant, heightConstant);
	mainMenuHUD.staticTexts["START"] = startTextStatic;
	
	Text screenTypeTextStatic = Text();
	screenTypeTextStatic.SetText("FULL SCREEN");
	screenTypeTextStatic.SetFont(&consolas32);
	screenTypeTextStatic.SetPosition(0.01f, -0.09f);
	screenTypeTextStatic.SetScale(0.73f, 0.73f);
	screenTypeTextStatic.SetRotation(0.0f);
	screenTypeTextStatic.SetDepth(0.0004f);
	screenTypeTextStatic.Update(widthConstant, heightConstant);
	mainMenuHUD.staticTexts["Full Screen"] = screenTypeTextStatic;
	
	Text creditTextStatic = Text();
	creditTextStatic.SetText("CREDIT");
	creditTextStatic.SetFont(&consolas32);
	creditTextStatic.SetPosition(0.01f, -0.29f);
	creditTextStatic.SetScale(0.75f, 0.75f);
	creditTextStatic.SetRotation(0.0f);
	creditTextStatic.SetDepth(0.0004f);
	creditTextStatic.Update(widthConstant, heightConstant);
	mainMenuHUD.staticTexts["CREDIT"] = creditTextStatic;

	Text quitTextStatic = Text();
	quitTextStatic.SetText("QUIT");
	quitTextStatic.SetFont(&consolas32);
	quitTextStatic.SetPosition(0.01f, -0.49f);
	quitTextStatic.SetScale(0.75f, 0.75f);
	quitTextStatic.SetRotation(0.0f);
	quitTextStatic.SetDepth(0.0004f);
	quitTextStatic.Update(widthConstant, heightConstant);
	mainMenuHUD.staticTexts["QUIT"] = quitTextStatic;

	mainMenuHUD.buttons.push_back({ "ButtonStart", "START" });
	mainMenuHUD.buttons.push_back({ "ButtonScreenType", "Full Screen" });
	mainMenuHUD.buttons.push_back({ "ButtonCredit", "CREDIT" });
	mainMenuHUD.buttons.push_back({ "ButtonQuit", "QUIT" });

	mainMenuHUD.name = std::string("MainMenuHUD");
}

void Tetris::HUDData::LoadLogoHUD()
{
	std::string filepath = XML_PATH;
	filepath += "logoHud.xml";
	std::vector<Sprite> xml_items = LoadHudFromXML(filepath);
	// insert the xml items into the hud vector
	for (int i = 0; i < xml_items.size(); i++)
	{
		logoHUD.sprites[xml_items[i].GetName()] = xml_items[i];
		logoHUD.sprites[xml_items[i].GetName()].SetAlpha(0);
	}

	Text teamName = Text();
	teamName.SetText("Team Red Presents");
	teamName.SetFont(&consolas32);
	teamName.SetPosition(0.0f, -0.2f);
	teamName.SetScale(2.0f, 2.0f);
	teamName.SetRotation(0.0f);
	teamName.SetDepth(0.0004f);
	teamName.SetAlpha(0);
	teamName.SetColor({ 1.0f, 0.1f, 0.1f });
	teamName.Update(widthConstant, heightConstant);
	logoHUD.staticTexts["TeamName"] = teamName;
}

void Tetris::HUDData::LoadCreditHUD()
{
	std::string filepath = XML_PATH;
	filepath += "creditHud.xml";
	std::vector<Sprite> xml_items = LoadHudFromXML(filepath);
	// insert the xml items into the hud vector
	for (int i = 0; i < xml_items.size(); i++)
	{
		creditHUD.sprites[xml_items[i].GetName()] = xml_items[i];
	}
}

std::vector<Sprite>	Tetris::HUDData::LoadHudFromXML(std::string filepath)
{
	std::vector<Sprite> result;

	tinyxml2::XMLDocument document;
	tinyxml2::XMLError error_message = document.LoadFile(filepath.c_str());
	if (error_message != tinyxml2::XML_SUCCESS)
	{
		std::cout << "XML file [" + filepath + "] did not load properly." << std::endl;
		return std::vector<Sprite>();
	}

	std::string name = document.FirstChildElement("hud")->FindAttribute("name")->Value();
	GW::MATH2D::GVECTOR2F screen_size;
	screen_size.x = atof(document.FirstChildElement("hud")->FindAttribute("width")->Value());
	screen_size.y = atof(document.FirstChildElement("hud")->FindAttribute("height")->Value());

	tinyxml2::XMLElement* current = document.FirstChildElement("hud")->FirstChildElement("element");
	while (current)
	{
		Sprite s = Sprite();
		name = current->FindAttribute("name")->Value();
		FLOAT x = atof(current->FindAttribute("pos_x")->Value());
		FLOAT y = atof(current->FindAttribute("pos_y")->Value());
		FLOAT sx = atof(current->FindAttribute("scale_x")->Value());
		FLOAT sy = atof(current->FindAttribute("scale_y")->Value());
		FLOAT r = atof(current->FindAttribute("rotation")->Value());
		FLOAT d = atof(current->FindAttribute("depth")->Value());
		GW::MATH2D::GVECTOR2F s_min, s_max;
		s_min.x = atof(current->FindAttribute("sr_x")->Value());
		s_min.y = atof(current->FindAttribute("sr_y")->Value());
		s_max.x = atof(current->FindAttribute("sr_w")->Value());
		s_max.y = atof(current->FindAttribute("sr_h")->Value());
		std::string tid = current->FindAttribute("textureName")->Value();

		s.SetName(name);
		s.SetScale(sx, sy);
		s.SetPosition(x, y);
		s.SetRotation(r);
		s.SetDepth(d);
		s.SetScissorRect({ s_min, s_max });
		s.SetTextureIndex(tid);

		result.push_back(s);

		current = current->NextSiblingElement();
	}
	return result;
}