// minimalistic code to draw a single triangle, this is not part of the API.
// required for compiling shaders on the fly, consider pre-compiling instead

#ifndef UIRENDERERLOGIC_H
#define UIRENDERERLOGIC_H

#include "../GameConfig.h"
#include "../Systems/LevelLogic.h"
#include "../UIs/Sprite.h"
#include "../UIs/font.h"
#include "../Components/Visuals.h"
#define LTEXTURES_PATH L"../Textures/"

namespace Tetris
{
	class UIRenderer
	{
		// vertex shader used for rendering textured quads
		const char* vertexShaderSource = R"(
		// an ultra simple hlsl vertex shader
		struct VS_IN
		{
			float2 pos : POSITION;
			float2 uv : TEXCOORD;
		};

		struct VS_OUT
		{
			float4 pos : SV_POSITION;
			float2 uv : TEXCOORD;
		};

		cbuffer SPRITE_DATA : register(b0)
		{
			float2 pos_offset;
			float2 scale;
			float rotation;
			float depth;
		};

		VS_OUT main(VS_IN input)
		{
			VS_OUT output = (VS_OUT)0;

			float2 r = float2(cos(rotation), sin(rotation));
			float2x2 rotate = float2x2(r.x, -r.y, r.y, r.x);
			float2 pos = pos_offset + mul(rotate, input.pos * scale);

			output.pos = float4(pos, depth, 1.0f);
			output.uv = input.uv;

			return output;
		}
		)";


		// pixel shader used for texturing 
		const char* pixelShaderSource = R"(
		// an ultra simple hlsl pixel shader

		Texture2D color : register(t0);
		SamplerState filter : register(s0);

		cbuffer materialBuffer
		{
			float4 material;
		}

		struct PS_IN
		{
			float4 pos : SV_POSITION;
			float2 uv : TEXCOORD;
		};

		float4 main(PS_IN input) : SV_TARGET 
		{	
			float4 retColor = color.Sample(filter, input.uv); 
			retColor.x = saturate(retColor.x *  material.x);
			retColor.y = saturate(retColor.y *  material.y);
			retColor.z = saturate(retColor.z *  material.z);
			retColor.w *= material.w;
			return retColor;
		}
		)";

		// enumeration to easily index into an array of textures
// mostly used for whoever is reading this can figure out which item is being indexed to
		//enum TEXTURE_ID { BG = 0, BOX, BAGBOX, FONT_CONSOLAS, COUNT };

		// renaming vector<Sprite> to be HUD
		// lazy programmers enjoy typing less

		// proxy handles
		GW::SYSTEM::GWindow									win;
		GW::GRAPHICS::GDirectX11Surface						d3d;
		GW::INPUT::GInput									inputProxy;

		// directx 11 related interface objects
		// buffer related interface objects
		Microsoft::WRL::ComPtr<ID3D11Buffer>				vertexBuffer;
		Microsoft::WRL::ComPtr<ID3D11Buffer>				indexBuffer;
		Microsoft::WRL::ComPtr<ID3D11Buffer>				constantBuffer;
		Microsoft::WRL::ComPtr<ID3D11Buffer>				materialBuffer;

		Microsoft::WRL::ComPtr<ID3D11Buffer>				vertexBufferText;
		//Microsoft::WRL::ComPtr<ID3D11Buffer>				vertexBufferDynamicText;

		// shader related interface objects
		Microsoft::WRL::ComPtr<ID3D11VertexShader>			vertexShader;
		Microsoft::WRL::ComPtr<ID3D11PixelShader>			pixelShader;
		Microsoft::WRL::ComPtr<ID3D11InputLayout>			vertexFormat;

		// texuring related interface objects
		std::unordered_map<std::string, Microsoft::WRL::ComPtr<ID3D11ShaderResourceView>>	shaderResourceView;
		Microsoft::WRL::ComPtr<ID3D11SamplerState>			samplerState;

		// blending related interface objects
		Microsoft::WRL::ComPtr<ID3D11BlendState>			blendState;
		Microsoft::WRL::ComPtr<ID3D11DepthStencilState>		depthStencilState;
		Microsoft::WRL::ComPtr<ID3D11RasterizerState>		rasterizerState;
		D3D11_VIEWPORT viewport;

		std::vector<HUD> HUDS;
		// variables used to store the client's width and height
		UINT												screenWidth = 0, screenHeight = 0;

		// structure representing the constant data
		// we will use for drawing our sprite
		struct SPRITE_DATA
		{
			GW::MATH::GVECTORF pos_scale;
			GW::MATH::GVECTORF rotation_depth;
		};
		GW::MATH::GVECTORF materialData = { 1,1,1,1 };//last three number is used for padding
		// variable to hold the constant buffer information for a sprite
		SPRITE_DATA											constantBufferData = { 0 };

		// function to load HUD information from an XML file
		// this helps to rapidly load sprites and organize information
		std::shared_ptr<flecs::world> game;
		// non-ownership handle to configuration settings
		std::weak_ptr<const GameConfig> gameConfig;
		// handle to our running ECS systems
		flecs::system startDraw;
		flecs::system updateDraw;
		flecs::system completeDraw;

		LevelLogic* levelLogic;
		SPRITE_DATA UpdateSpriteConstantBufferData(const Sprite& s);
		SPRITE_DATA UpdateTextConstantBufferData(const Text& s);
		ID3D11ShaderResourceView** GetShaderResource(std::string spriteName);

		float viewPortWidth, viewPortHeight = 0;
	public:
		bool Rendering = true;//temporary public bool to disable rendering uis;
		bool Init(std::shared_ptr<flecs::world> _game,
			std::weak_ptr<const GameConfig> _gameConfig,
			GW::GRAPHICS::GDirectX11Surface _d3d,
			GW::SYSTEM::GWindow _window,
			LevelLogic* _levelLogic
		);

		void InitializeVars(GW::SYSTEM::GWindow _win, GW::GRAPHICS::GDirectX11Surface _d3d);
		void SetupDrawcalls();
		~UIRenderer();

		void Update();
	};
}
#endif