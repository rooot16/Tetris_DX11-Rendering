// define all ECS components related to drawing
#include "../UIs/Sprite.h"
#include "../UIs/Font.h"
#ifndef VISUALS_H
#define VISUALS_H

// example space game (avoid name collisions)
namespace Tetris
{
	struct Button
	{
		std::string sprite;
		std::string text;
	};
	struct HUD
	{
		std::unordered_map<std::string, Sprite> sprites;
		std::unordered_map<std::string, Text> staticTexts;
		std::unordered_map<std::string, Text> dynamicTexts;
		//std::vector<Sprite> sprites;
		//std::vector<Text> staticTexts;
		//std::vector<Text> dynamicTexts;
		std::string name;
		int currentButtonIndex = -1;
		std::vector<Button> buttons;
	};
	struct Show {};

	//struct Texture { std::wstring name; };
	struct Color { GW::MATH2D::GVECTOR3F value; };
	struct SpeculaReflectivity { GW::MATH2D::GVECTOR3F value; };

	struct Material {
		Color diffuse = { 1, 1, 1 };
		float transparency;
		SpeculaReflectivity speculaReflectivity = { 1, 1, 1 };
		float specularExponent;
	};
};

#endif