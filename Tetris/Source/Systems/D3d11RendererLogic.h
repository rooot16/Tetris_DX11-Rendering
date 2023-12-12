// The rendering system is responsible for drawing all objects
#ifndef VULKANRENDERERLOGIC_H
#define VULKANRENDERERLOGIC_H

// Contains our global game settings
#include "../GameConfig.h"
#include "../load_data_oriented.h"
#include "../DirectionalLight.h"
#include "../Board.h"
#include "LevelLogic.h"

// example space game (avoid name collisions)
namespace ESG
{
	class D3D11RendererLogic
	{
		struct PipelineHandles
		{
			ID3D11DeviceContext* context;
			ID3D11RenderTargetView* targetView;
			ID3D11DepthStencilView* depthStencil;
		};
		struct SceneData
		{
			GW::MATH::GVECTORF sunDirection, sunColor, sunAmbient, camPosition;
			GW::MATH::GMATRIXF viewMatrix, projectionMatrix, lightProjectionMatrix, lightViewMatrix;
		};

		struct MeshData
		{
			unsigned int useLight;
			unsigned int useDepth = 1;
			unsigned int padding2 = 0;
			unsigned int padding3 = 0;
		};

		struct MeshInfo
		{
			GW::MATH::GMATRIXF worldMatrix;
			GW::MATH2D::GVECTOR3F color;
			float transparency;
			GW::MATH2D::GVECTOR3F speculaReflectivity;
			float specularExponent;
		};

		struct MeshInstanceData
		{
			unsigned int vertexStart, indexStart, indexCount, instanceCount, instanceStartLocation;
			std::wstring texture;
		};

		struct PrefabData
		{
			std::vector<MeshInstanceData> meshData;
			std::vector <MeshInfo> meshInfo;
		};

		// shared connection to the main ECS engine
		std::shared_ptr<flecs::world> game;
		// non-ownership handle to configuration settings
		std::weak_ptr<const GameConfig> gameConfig;
		// handle to our running ECS systems
		flecs::system startDraw;
		flecs::system updateDraw;
		flecs::system completeDraw;
		// Used to query screen dimensions
		GW::SYSTEM::GWindow window;
		GW::GRAPHICS::GDirectX11Surface d3d;
		// Vulkan resources used for rendering
		Microsoft::WRL::ComPtr<ID3D11VertexShader>	vertexShader;
		Microsoft::WRL::ComPtr<ID3D11VertexShader>	shadowVertexShader;
		Microsoft::WRL::ComPtr<ID3D11PixelShader>	pixelShader;
		Microsoft::WRL::ComPtr<ID3D11PixelShader>	shadowPixelShader;
		Microsoft::WRL::ComPtr<ID3D11InputLayout>	vertexFormat;
		Microsoft::WRL::ComPtr<ID3D11InputLayout>	shadowVertexFormat;

		Microsoft::WRL::ComPtr<ID3D11Buffer>		vertexBuffer;
		Microsoft::WRL::ComPtr<ID3D11Buffer>		indexBuffer;
		Microsoft::WRL::ComPtr<ID3D11Buffer>		sceneBuffer;
		Microsoft::WRL::ComPtr<ID3D11Buffer>		meshBuffer;
		Microsoft::WRL::ComPtr<ID3D11Buffer>		meshInstanceBuffer;

		Microsoft::WRL::ComPtr<ID3D11ShaderResourceView>	shaderResourceView;
		Microsoft::WRL::ComPtr<ID3D11SamplerState>			samplerState;

		Microsoft::WRL::ComPtr<ID3D11DepthStencilState> depthStencilStateLeq;
		Microsoft::WRL::ComPtr<ID3D11DepthStencilState> depthStencilTransparent;

		std::unordered_map<std::wstring, Microsoft::WRL::ComPtr<ID3D11ShaderResourceView>>	textures;
		std::unordered_map<int, int> transparentObjList;
		std::vector<MeshInstanceData> transparentObjs;

		ID3D11BlendState* blendState;

		GW::MATH::GMATRIXF viewMatrix = GW::MATH::GIdentityMatrixF;
		GW::MATH::GMATRIXF projectionMatrix = GW::MATH::GIdentityMatrixF;
		GW::MATH::GMATRIXF sunMatrix = GW::MATH::GIdentityMatrixF;

		DirectionalLight sun;

		SceneData sceneData;
		MeshData meshData;
		Level_Data levelData;

		std::vector<MeshInfo> meshes;
		std::vector<MeshInstanceData> levelMeshInstances;


		unsigned int screenWidth;
		unsigned int screenHeight;
		Microsoft::WRL::ComPtr<ID3D11Texture2D> shadowMap;
		Microsoft::WRL::ComPtr<ID3D11DepthStencilView> shadowDepthView;
		Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> shadowResourceView;
		Microsoft::WRL::ComPtr<ID3D11SamplerState> shadowComparisonSampler;
		Microsoft::WRL::ComPtr<ID3D11RasterizerState> drawingRenderState;
		Microsoft::WRL::ComPtr<ID3D11RasterizerState> shadowRenderState;
		Microsoft::WRL::ComPtr<ID3D11RasterizerState> transparentRenderState;
		D3D11_VIEWPORT shadowViewport;
		D3D11_VIEWPORT renderViewPort;

		float shadowMapDimension = 8192;
		int cubeMapInstanceIndex = -1;
		float zNear = 0.1;
		float zFar = 256;
		float orthogonalCamSize = 150;
		//-------------------------------------------

		std::unordered_map<std::string, PrefabData> prefabs;
		std::unordered_map<std::string, std::vector<MeshInstanceData>> dynamicObjectPools;
		std::unordered_map < std::string, std::vector<MeshInfo>> dynamicObjectMeshes;


		float inputTimer = 0;
		float deltaTime = 0;
		std::chrono::steady_clock::time_point lastUpdate;

		int frameElapsed = 0;
		float frameTimer = 0;
		int fps = 0;

		//-------------------------------------------
		Board* boardTest;

		LevelLogic* level;

		PipelineHandles curHandles;

		// used to trigger clean up of vulkan resources
		GW::CORE::GEventReceiver shutdown;
	public:
		// attach the required logic to the ECS 
		bool Init(	std::shared_ptr<flecs::world> _game,
					std::weak_ptr<const GameConfig> _gameConfig,
					GW::GRAPHICS::GDirectX11Surface _d3d,
					GW::SYSTEM::GWindow _window,
					LevelLogic* _level);
		// control if the system is actively running
		bool Activate(bool runSystem);
		void UpdatePerspectiveRatio();
		// release any resources allocated by the system
		bool Shutdown();

		void UpdateBoard();
		int WindowStyle = 0;
		bool Render = true;
		bool isPerspective = false;
	private:
		std::string texturePath = "../Textures/";
		void InitializeVars(GW::SYSTEM::GWindow _win, GW::GRAPHICS::GDirectX11Surface _d3d, const char* file = "../GameLevel.txt");
		void LoadLevel(const char* file = "../GameLevel.txt");
		void InitializeGraphics();
		void InitializeVertexBuffer(ID3D11Device* creator);
		void InitializeInstanceBuffer(ID3D11Device* creator);
		void InitializePipeline(ID3D11Device* creator);
		void CreateVertexInputLayout(ID3D11Device* creator, Microsoft::WRL::ComPtr<ID3DBlob>& vsBlob);

		//void PrintLabeledDebugString(const char* label, const char* toPrint);
		PipelineHandles ESG::D3D11RendererLogic::GetCurrentPipelineHandles();
		void SetBuffers(PipelineHandles& handler);
		void SetUpPipeline(PipelineHandles handles);
		void DrawShadowMap(PipelineHandles& handler);
		void DrawDynamicObjects(PipelineHandles& handler);
		void SetDepth(PipelineHandles& handler, bool shouldUseDepth);
		void SetTexture(std::wstring texturePath, PipelineHandles& handler, bool shouldUseLight);

		std::string ReadFileIntoString(const char* filePath);
		bool SetupDrawcalls();
		void ReleasePipelineHandles(PipelineHandles toRelease);

		Microsoft::WRL::ComPtr<ID3DBlob> CompileVertexShader(ID3D11Device* creator, UINT compilerFlags);
		Microsoft::WRL::ComPtr<ID3DBlob> CompilePixelShader(ID3D11Device* creator, UINT compilerFlags);
		Microsoft::WRL::ComPtr<ID3DBlob> CompileShadowVertexShader(ID3D11Device* creator, UINT compilerFlags);
		Microsoft::WRL::ComPtr<ID3DBlob> CompileShadowPixelShader(ID3D11Device* creator, UINT compilerFlags);
	private:
		// Uniform Data Definitions
		static constexpr unsigned int Instance_Max = 240;
		//struct INSTANCE_UNIFORMS
		//{
		//	GW::MATH::GMATRIXF instance_transforms[Instance_Max];
		//	GW::MATH::GVECTORF instance_colors[Instance_Max];
		//}instanceData;
		// how many instances will be drawn this frame

		int draw_counter = 0;
		int instanceCounter = 0;
		std::vector<MeshInstanceData> dynamicInstances;
	};
};

#endif


