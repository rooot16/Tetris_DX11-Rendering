#include "D3d11RendererLogic.h"
#include "../Components/Identification.h"
#include "../Components/Visuals.h"
#include "../Components/Physics.h"


using namespace ESG; // Example Space Game

//void  ESG::VulkanRendererLogic::PrintLabeledDebugString(const char* label, const char* toPrint)
//{
//	std::cout << label << toPrint << std::endl;
//#if defined WIN32 //OutputDebugStringA is a windows-only function 
//	OutputDebugStringA(label);
//	OutputDebugStringA(toPrint);
//#endif
//}

bool ESG::D3D11RendererLogic::Init(	std::shared_ptr<flecs::world> _game, 
								std::weak_ptr<const GameConfig> _gameConfig,
								GW::GRAPHICS::GDirectX11Surface _d3d,
								GW::SYSTEM::GWindow _window,
								LevelLogic* _level )
{
	// save a handle to the ECS & game settings
	game = _game;
	gameConfig = _gameConfig;
	d3d = _d3d;
	window = _window;
	level = _level;

	boardTest = level->GetBoard();

	InitializeVars(window, d3d);

	if (SetupDrawcalls() == false)
		return false;
	// GVulkanSurface will inform us when to release any allocated resources
	//shutdown.Create(d3d, [&]() {
	//	if (+shutdown.Find(GW::GRAPHICS::GVulkanSurface::Events::RELEASE_RESOURCES, true)) {
	//		boardTest->~Board(); // unlike D3D we must be careful about destroy timing
	//	}
	//}); 
	return true;
}

bool ESG::D3D11RendererLogic::Activate(bool runSystem)
{
	if (startDraw.is_alive() &&
		updateDraw.is_alive() &&
		completeDraw.is_alive()) {
		if (runSystem) {
			startDraw.enable();
			updateDraw.enable();
			completeDraw.enable();
		}
		else {
			startDraw.disable();
			updateDraw.disable();
			completeDraw.disable();
		}
		return true;
	}
	return false;
}

bool ESG::D3D11RendererLogic::Shutdown()
{
	startDraw.destruct();
	updateDraw.destruct();
	completeDraw.destruct();
	return true; // vulkan resource shutdown handled via GEvent in Init()
}

//std::string ESG::VulkanRendererLogic::ShaderAsString(const char* shaderFilePath)
//{
//	std::string output;
//	unsigned int stringLength = 0;
//	GW::SYSTEM::GFile file; file.Create();
//	file.GetFileSize(shaderFilePath, stringLength);
//	if (stringLength && +file.OpenBinaryRead(shaderFilePath)) {
//		output.resize(stringLength);
//		file.Read(&output[0], stringLength);
//	}
//	else
//		std::cout << "ERROR: Shader Source File \"" << shaderFilePath << "\" Not Found!" << std::endl;
//	return output;
//}

Microsoft::WRL::ComPtr<ID3DBlob> ESG::D3D11RendererLogic::CompileVertexShader(ID3D11Device* creator, UINT compilerFlags)
{
	std::string vertexShaderSource = ReadFileIntoString("../Shaders/VertexShader.hlsl");

	Microsoft::WRL::ComPtr<ID3DBlob> vsBlob, errors;

	HRESULT compilationResult =
		D3DCompile(vertexShaderSource.c_str(), vertexShaderSource.length(),
			nullptr, nullptr, nullptr, "main", "vs_4_0", compilerFlags, 0,
			vsBlob.GetAddressOf(), errors.GetAddressOf());

	if (SUCCEEDED(compilationResult))
	{
		creator->CreateVertexShader(vsBlob->GetBufferPointer(),
			vsBlob->GetBufferSize(), nullptr, vertexShader.GetAddressOf());
	}
	else
	{
		//PrintLabeledDebugString("Vertex Shader Errors:\n", (char*)errors->GetBufferPointer());
		abort();
		return nullptr;
	}

	return vsBlob;
}

Microsoft::WRL::ComPtr<ID3DBlob> ESG::D3D11RendererLogic::CompilePixelShader(ID3D11Device* creator, UINT compilerFlags)
{
	std::string pixelShaderSource = ReadFileIntoString("../Shaders/PixelShader.hlsl");

	Microsoft::WRL::ComPtr<ID3DBlob> psBlob, errors;

	HRESULT compilationResult =
		D3DCompile(pixelShaderSource.c_str(), pixelShaderSource.length(),
			nullptr, nullptr, nullptr, "main", "ps_4_0", compilerFlags, 0,
			psBlob.GetAddressOf(), errors.GetAddressOf());

	if (SUCCEEDED(compilationResult))
	{
		creator->CreatePixelShader(psBlob->GetBufferPointer(),
			psBlob->GetBufferSize(), nullptr, pixelShader.GetAddressOf());
	}
	else
	{
		//PrintLabeledDebugString("Pixel Shader Errors:\n", (char*)errors->GetBufferPointer());
		abort();
		return nullptr;
	}

	return psBlob;
}

Microsoft::WRL::ComPtr<ID3DBlob> ESG::D3D11RendererLogic::CompileShadowVertexShader(ID3D11Device* creator, UINT compilerFlags)
{
	std::string vertexShaderSource = ReadFileIntoString("../Shaders/VSShadowTest.hlsl");

	Microsoft::WRL::ComPtr<ID3DBlob> vsBlob, errors;

	HRESULT compilationResult =
		D3DCompile(vertexShaderSource.c_str(), vertexShaderSource.length(),
			nullptr, nullptr, nullptr, "main", "vs_4_0", compilerFlags, 0,
			vsBlob.GetAddressOf(), errors.GetAddressOf());

	if (SUCCEEDED(compilationResult))
	{
		creator->CreateVertexShader(vsBlob->GetBufferPointer(),
			vsBlob->GetBufferSize(), nullptr, shadowVertexShader.GetAddressOf());
	}
	else
	{
		//PrintLabeledDebugString("Vertex Shader Errors:\n", (char*)errors->GetBufferPointer());
		abort();
		return nullptr;
	}

	return vsBlob;
}

Microsoft::WRL::ComPtr<ID3DBlob> ESG::D3D11RendererLogic::CompileShadowPixelShader(ID3D11Device* creator, UINT compilerFlags)
{
	std::string pixelShaderSource = ReadFileIntoString("../Shaders/PSShadowTest.hlsl");

	Microsoft::WRL::ComPtr<ID3DBlob> psBlob, errors;

	HRESULT compilationResult =
		D3DCompile(pixelShaderSource.c_str(), pixelShaderSource.length(),
			nullptr, nullptr, nullptr, "main", "ps_4_0", compilerFlags, 0,
			psBlob.GetAddressOf(), errors.GetAddressOf());

	if (SUCCEEDED(compilationResult))
	{
		creator->CreatePixelShader(psBlob->GetBufferPointer(),
			psBlob->GetBufferSize(), nullptr, shadowPixelShader.GetAddressOf());
	}
	else
	{
		//PrintLabeledDebugString("Pixel Shader Errors:\n", (char*)errors->GetBufferPointer());
		abort();
		return nullptr;
	}

	return psBlob;
}

void ESG::D3D11RendererLogic::InitializeVars(GW::SYSTEM::GWindow _win, GW::GRAPHICS::GDirectX11Surface _d3d, const char* file)
{
	window = _win;
	d3d = _d3d;

	meshes.clear();
	levelMeshInstances.clear();
	transparentObjList.clear();
	transparentObjs.clear();
	textures.clear();

	vertexShader.Reset();
	shadowVertexShader.Reset();
	pixelShader.Reset();
	shadowPixelShader.Reset();
	vertexFormat.Reset();
	shadowVertexFormat.Reset();
	vertexBuffer.Reset();
	indexBuffer.Reset();
	sceneBuffer.Reset();
	meshBuffer.Reset();
	meshInstanceBuffer.Reset();
	shaderResourceView.Reset();
	samplerState.Reset();
	depthStencilStateLeq.Reset();
	depthStencilTransparent.Reset();
	shadowMap.Reset();
	shadowDepthView.Reset();
	shadowResourceView.Reset();
	shadowComparisonSampler.Reset();
	drawingRenderState.Reset();
	shadowRenderState.Reset();
	transparentRenderState.Reset();

	viewMatrix = GW::MATH::GIdentityMatrixF;
	projectionMatrix = GW::MATH::GIdentityMatrixF;
	sunMatrix = GW::MATH::GIdentityMatrixF;

	LoadLevel(file);
	flecs::world world;


	if (std::strcmp(file, "../GameLevel.txt") == 0)
	{
		sun =
		{
			{ 0.9f, 0.9f, 1.0f, 1.0f },
			{ 0.1, -0.2, 1 },
			{ 0.1f, 0.1f, 0.1f, 1.0f },
			1, true
		};
	}
	sun.BuildMatrix(zNear, zFar, 256, 256, 30);


	GW::MATH::GVECTORF viewMatrixTranslation = { 0.0f, 0.0f, -25.0f, 1 };
	GW::MATH::GMatrix::TranslateGlobalF(viewMatrix, viewMatrixTranslation, viewMatrix);
	GW::MATH::GMatrix::LookAtLHF(viewMatrix.row4, GW::MATH::GVECTORF{ 0.0f, 0.0f, 0.0f }, GW::MATH::GVECTORF{ 0.0f, 1.0f, 0.0f }, viewMatrix);

	float ratio = 0;
	d3d.GetAspectRatio(ratio);
	//projectionMatrix.row1 = { 2.0f / (orthogonalCamSize * ratio), 0, 0, 0 };
	//projectionMatrix.row2 = { 0, 2.0f / orthogonalCamSize, 0, 0 };
	//projectionMatrix.row3 = { 0, 0, 1.0f / (zFar - zNear), 0 };
	//projectionMatrix.row4 = { 0, 0, zNear / (zNear - zFar), 1 };
	if (boardTest)
	{
		float multiplier = boardTest->GetColumnCount() > boardTest->GetRowCount() ?
			(boardTest->GetColumnCount() + 2) * 2 / 84 :
			(boardTest->GetRowCount() + 2) * 2 / 84;
		projectionMatrix.row1 = { 2.0f / (orthogonalCamSize * multiplier), 0, 0, 0 };
		projectionMatrix.row2 = { 0, 2.0f / (orthogonalCamSize * multiplier * (9.0f / 16)), 0, 0 };
		projectionMatrix.row3 = { 0, 0, 1.0f / (zFar - zNear), 0 };
		projectionMatrix.row4 = { 0, 0, zNear / (zNear - zFar), 1 };
	}
	


	sun.NormalizeDirection();

	//GW::MATH::GMatrix::ProjectionDirectXLHF(G2D_DEGREE_TO_RADIAN_F(65), ratio, zNear, zFar, projectionMatrix);


	sceneData.viewMatrix = viewMatrix;
	sceneData.projectionMatrix = projectionMatrix;
	sceneData.sunDirection = sun.LightDirection;
	sceneData.sunColor = sun.LightColor;
	sceneData.sunAmbient = sun.LightAmbient;
	sceneData.lightProjectionMatrix = sun.ProjectionMatrix;
	sceneData.lightViewMatrix = sun.ViewMatrix;
	sceneData.camPosition = viewMatrixTranslation;

	meshData.useLight = 1;
	InitializeGraphics();
}

void ESG::D3D11RendererLogic::LoadLevel(const char* file)
{
	GW::SYSTEM::GLog log; // handy for logging any messages/warning/errors
	// begin loading level
	//log.Create("../LevelLoaderLog.txt");
	log.EnableConsoleLogging(true); // mirror output to the console
	log.Log("Start Program.");

	levelData.LoadLevel(file, "../Models", log);

	window.GetClientWidth(screenWidth);
	window.GetClientHeight(screenHeight);
}

void ESG::D3D11RendererLogic::InitializeGraphics()
{
	ID3D11Device* creator;
	d3d.GetDevice((void**)&creator);

	InitializeVertexBuffer(creator);
	InitializeInstanceBuffer(creator);

	D3D11_SUBRESOURCE_DATA bData = { &levelData.levelIndices.data()[0], 0, 0 };
	CD3D11_BUFFER_DESC bDesc(levelData.levelIndices.size() * 4, D3D11_BIND_INDEX_BUFFER);
	creator->CreateBuffer(&bDesc, &bData, indexBuffer.GetAddressOf());

	D3D11_SUBRESOURCE_DATA bData1 = { &sceneData, 0, 0 };
	CD3D11_BUFFER_DESC bDesc1(sizeof(sceneData), D3D11_BIND_CONSTANT_BUFFER, D3D11_USAGE_DYNAMIC, D3D11_CPU_ACCESS_WRITE);
	creator->CreateBuffer(&bDesc1, &bData1, sceneBuffer.GetAddressOf());

	HRESULT hr;
	D3D11_SUBRESOURCE_DATA bData2 = { &meshData, 0, 0 };
	CD3D11_BUFFER_DESC bDesc2(sizeof(meshData), D3D11_BIND_CONSTANT_BUFFER, D3D11_USAGE_DYNAMIC, D3D11_CPU_ACCESS_WRITE);
	hr = creator->CreateBuffer(&bDesc2, &bData2, meshBuffer.GetAddressOf());

	D3D11_BLEND_DESC blendDesc;
	blendDesc.AlphaToCoverageEnable = false;
	blendDesc.IndependentBlendEnable = false;
	blendDesc.RenderTarget[0].BlendEnable = true;
	blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ZERO;
	blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
	blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D10_COLOR_WRITE_ENABLE_ALL;

	creator->CreateBlendState(&blendDesc, &blendState);


	D3D11_DEPTH_STENCIL_DESC depthStencilDesc;
	depthStencilDesc = { 0 };
	depthStencilDesc.DepthEnable = true;
	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
	creator->CreateDepthStencilState(&depthStencilDesc, depthStencilStateLeq.GetAddressOf());

	D3D11_DEPTH_STENCIL_DESC depthStencilDescTransparent;
	depthStencilDescTransparent = { 0 };
	depthStencilDescTransparent.DepthEnable = true;
	depthStencilDescTransparent.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	depthStencilDescTransparent.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;


	creator->CreateDepthStencilState(&depthStencilDescTransparent, depthStencilTransparent.GetAddressOf());

	CD3D11_SAMPLER_DESC samp_desc = CD3D11_SAMPLER_DESC(CD3D11_DEFAULT());
	creator->CreateSamplerState(&samp_desc, samplerState.GetAddressOf());

	//shadow map testing-------------------------------------------------------
	D3D11_TEXTURE2D_DESC shadowMapDesc;
	ZeroMemory(&shadowMapDesc, sizeof(D3D11_TEXTURE2D_DESC));
	shadowMapDesc.Format = DXGI_FORMAT_R24G8_TYPELESS;
	shadowMapDesc.MipLevels = 1;
	shadowMapDesc.ArraySize = 1;
	shadowMapDesc.SampleDesc.Count = 1;
	shadowMapDesc.SampleDesc.Quality = 0;
	shadowMapDesc.Usage = D3D11_USAGE_DEFAULT;
	shadowMapDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_DEPTH_STENCIL;
	shadowMapDesc.Width = static_cast<UINT>(shadowMapDimension);
	shadowMapDesc.Height = static_cast<UINT>(shadowMapDimension);

	hr = creator->CreateTexture2D(
		&shadowMapDesc,
		nullptr,
		&shadowMap
	);

	D3D11_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc;
	ZeroMemory(&depthStencilViewDesc, sizeof(D3D11_DEPTH_STENCIL_VIEW_DESC));
	depthStencilViewDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	depthStencilViewDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
	depthStencilViewDesc.Texture2D.MipSlice = 0;

	D3D11_SHADER_RESOURCE_VIEW_DESC shaderResourceViewDesc;
	ZeroMemory(&shaderResourceViewDesc, sizeof(D3D11_SHADER_RESOURCE_VIEW_DESC));
	shaderResourceViewDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
	shaderResourceViewDesc.Format = DXGI_FORMAT_R24_UNORM_X8_TYPELESS;
	shaderResourceViewDesc.Texture2D.MipLevels = 1;

	hr = creator->CreateDepthStencilView(
		shadowMap.Get(),
		&depthStencilViewDesc,
		&shadowDepthView
	);

	hr = creator->CreateShaderResourceView(
		shadowMap.Get(),
		&shaderResourceViewDesc,
		&shadowResourceView
	);

	D3D11_SAMPLER_DESC comparisonSamplerDesc;
	ZeroMemory(&comparisonSamplerDesc, sizeof(D3D11_SAMPLER_DESC));
	comparisonSamplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_BORDER;
	comparisonSamplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_BORDER;
	comparisonSamplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_BORDER;
	comparisonSamplerDesc.BorderColor[0] = 1.0f;
	comparisonSamplerDesc.BorderColor[1] = 1.0f;
	comparisonSamplerDesc.BorderColor[2] = 1.0f;
	comparisonSamplerDesc.BorderColor[3] = 1.0f;
	comparisonSamplerDesc.MinLOD = 0.f;
	comparisonSamplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
	comparisonSamplerDesc.MipLODBias = 0.f;
	comparisonSamplerDesc.MaxAnisotropy = 0;
	comparisonSamplerDesc.ComparisonFunc = D3D11_COMPARISON_LESS;
	//comparisonSamplerDesc.Filter = D3D11_FILTER_COMPARISON_MIN_MAG_MIP_POINT;

	creator->CreateSamplerState(
		&comparisonSamplerDesc,
		&shadowComparisonSampler
	);

	D3D11_RASTERIZER_DESC drawingRenderStateDesc;
	ZeroMemory(&drawingRenderStateDesc, sizeof(D3D11_RASTERIZER_DESC));
	drawingRenderStateDesc.CullMode = D3D11_CULL_BACK;
	drawingRenderStateDesc.FillMode = D3D11_FILL_SOLID;
	drawingRenderStateDesc.DepthClipEnable = true;
	creator->CreateRasterizerState(
		&drawingRenderStateDesc,
		&drawingRenderState
	);

	D3D11_RASTERIZER_DESC shadowRenderStateDesc;
	ZeroMemory(&shadowRenderStateDesc, sizeof(D3D11_RASTERIZER_DESC));
	shadowRenderStateDesc.CullMode = D3D11_CULL_FRONT;
	shadowRenderStateDesc.FillMode = D3D11_FILL_SOLID;
	shadowRenderStateDesc.DepthBias = 0.001;
	shadowRenderStateDesc.DepthBiasClamp = 0.0f;
	shadowRenderStateDesc.SlopeScaledDepthBias = 1.0f;

	shadowRenderStateDesc.DepthClipEnable = true;
	creator->CreateRasterizerState(
		&shadowRenderStateDesc,
		&shadowRenderState
	);

	D3D11_RASTERIZER_DESC transparentRenderStateDesc;
	ZeroMemory(&transparentRenderStateDesc, sizeof(D3D11_RASTERIZER_DESC));
	transparentRenderStateDesc.CullMode = D3D11_CULL_NONE;
	transparentRenderStateDesc.FillMode = D3D11_FILL_SOLID;
	transparentRenderStateDesc.DepthClipEnable = true;
	creator->CreateRasterizerState(
		&transparentRenderStateDesc,
		&transparentRenderState
	);

	ZeroMemory(&shadowViewport, sizeof(D3D11_VIEWPORT));
	shadowViewport.Height = static_cast<float>(shadowMapDimension);
	shadowViewport.Width = static_cast<float>(shadowMapDimension);
	shadowViewport.TopLeftX = 0.0f;
	shadowViewport.TopLeftY = 0.0f;
	shadowViewport.MinDepth = 0.f;
	shadowViewport.MaxDepth = 1.f;

	ZeroMemory(&renderViewPort, sizeof(D3D11_VIEWPORT));
	renderViewPort.Height = 0;
	renderViewPort.Width = 0;
	renderViewPort.TopLeftX = 0.0f;
	renderViewPort.TopLeftY = 0.0f;
	renderViewPort.MinDepth = 0.f;
	renderViewPort.MaxDepth = 1.f;
	UpdatePerspectiveRatio();
	//---------------------------------------------------------------------------------------
	InitializePipeline(creator);
	// free temporary handle
	creator->Release();
}

void ESG::D3D11RendererLogic::InitializeVertexBuffer(ID3D11Device* creator)
{
	int vertsAmount = levelData.levelVertices.size();
	float* verts = new float[vertsAmount * 12];
	for (int i = 0; i < vertsAmount; i++)
	{
		int index = i * 12;
		verts[index] = levelData.levelVertices[i].pos.x;
		verts[index + 1] = levelData.levelVertices[i].pos.y;
		verts[index + 2] = levelData.levelVertices[i].pos.z;
		verts[index + 3] = 1;

		verts[index + 4] = levelData.levelVertices[i].uvw.x;
		verts[index + 5] = levelData.levelVertices[i].uvw.y;
		verts[index + 6] = levelData.levelVertices[i].uvw.z;
		verts[index + 7] = 0;

		verts[index + 8] = levelData.levelVertices[i].nrm.x;
		verts[index + 9] = levelData.levelVertices[i].nrm.y;
		verts[index + 10] = levelData.levelVertices[i].nrm.z;
		verts[index + 11] = 0;
	}
	D3D11_SUBRESOURCE_DATA bData = { &verts[0], 0, 0};
	CD3D11_BUFFER_DESC bDesc(vertsAmount * 48, D3D11_BIND_VERTEX_BUFFER);
	creator->CreateBuffer(&bDesc, &bData, vertexBuffer.GetAddressOf());
}

void ESG::D3D11RendererLogic::InitializeInstanceBuffer(ID3D11Device* creator)
{
	for (int i = 0; i < levelData.levelInstances.size(); i++)
	{
		Level_Data::MODEL_INSTANCES perModelInstance = levelData.levelInstances[i];
		Level_Data::LEVEL_MODEL model = levelData.levelModels[perModelInstance.modelIndex];

		std::string modelName = model.filename;
		modelName = modelName.substr(0, modelName.find_last_of('.'));


		std::wstring prefabTexture;
		std::vector<MeshInfo> prefabMaterial;
		for (int j = 0; j < model.meshCount; j++)
		{
			H2B::MESH perMeshInstance = levelData.levelMeshes[model.meshStart + j];
			MeshInstanceData perMeshInstanceData;
			MeshInfo perMeshInfo;
			perMeshInstanceData.vertexStart = model.vertexStart;
			perMeshInstanceData.indexStart = model.indexStart + perMeshInstance.drawInfo.indexOffset;
			perMeshInstanceData.indexCount = perMeshInstance.drawInfo.indexCount;
			perMeshInstanceData.instanceCount = 0;
			perMeshInstanceData.instanceStartLocation = meshes.size();

			if (levelData.levelMaterials[model.materialStart + j].map_Kd != nullptr)
			{
				std::string str = levelData.levelMaterials[model.materialStart + j].map_Kd;
				int index = str.find_last_of("//");
				str = texturePath + str.substr(index + 1);
				str = str.substr(0, str.find_last_of('.')) + ".dds";
				if (str.c_str() == texturePath + "skybox.dds")
				{
					cubeMapInstanceIndex = meshes.size();
				}
				int size_needed = MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), NULL, 0);
				std::wstring wstrTo(size_needed, 0);
				MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), &wstrTo[0], size_needed);
				perMeshInstanceData.texture = wstrTo;
				prefabTexture = wstrTo;
			}
			if (levelData.levelMaterials[model.materialStart + j].attrib.d < 1)
			{
				transparentObjList.insert({ meshes.size(), 1 });
			}


			perMeshInfo.color.x = levelData.levelMaterials[model.materialStart + j].attrib.Kd.x;
			perMeshInfo.color.y = levelData.levelMaterials[model.materialStart + j].attrib.Kd.y;
			perMeshInfo.color.z = levelData.levelMaterials[model.materialStart + j].attrib.Kd.z;
			perMeshInfo.transparency = levelData.levelMaterials[model.materialStart + j].attrib.d;
			perMeshInfo.speculaReflectivity.x = levelData.levelMaterials[model.materialStart + j].attrib.Ks.x;
			perMeshInfo.speculaReflectivity.y = levelData.levelMaterials[model.materialStart + j].attrib.Ks.y;
			perMeshInfo.speculaReflectivity.z = levelData.levelMaterials[model.materialStart + j].attrib.Ks.z;
			perMeshInfo.specularExponent = levelData.levelMaterials[model.materialStart + j].attrib.Ns;

			MeshInfo prefabMesh;
			prefabMesh.color.x = levelData.levelMaterials[model.materialStart + j].attrib.Kd.x;
			prefabMesh.color.y = levelData.levelMaterials[model.materialStart + j].attrib.Kd.y;
			prefabMesh.color.z = levelData.levelMaterials[model.materialStart + j].attrib.Kd.z;
			prefabMesh.transparency = levelData.levelMaterials[model.materialStart + j].attrib.d;
			prefabMesh.speculaReflectivity.x = levelData.levelMaterials[model.materialStart + j].attrib.Ks.x;
			prefabMesh.speculaReflectivity.y = levelData.levelMaterials[model.materialStart + j].attrib.Ks.y;
			prefabMesh.speculaReflectivity.z = levelData.levelMaterials[model.materialStart + j].attrib.Ks.z;
			prefabMesh.specularExponent = levelData.levelMaterials[model.materialStart + j].attrib.Ns;
			

			for (int k = 0; k < perModelInstance.transformCount; k++)
			{
				perMeshInfo.worldMatrix = levelData.levelTransforms[perModelInstance.transformStart + k];
				prefabMesh.worldMatrix = levelData.levelTransforms[perModelInstance.transformStart + k];
				perMeshInstanceData.instanceCount++;
				meshes.push_back(perMeshInfo);
				prefabMaterial.push_back(prefabMesh);
			}
			levelMeshInstances.push_back(perMeshInstanceData);
			if (levelData.levelMaterials[model.materialStart + j].attrib.d < 1)
			{
				transparentObjs.push_back(perMeshInstanceData);
			}
		}

		PrefabData m;
		MeshInstanceData mm;
		for (int i = model.meshStart; i < model.meshStart + model.meshCount; i++)
		{
			mm.indexStart = levelData.levelMeshes[i].drawInfo.indexOffset + model.indexStart;
			mm.indexCount = levelData.levelMeshes[i].drawInfo.indexCount;
			mm.vertexStart = model.vertexStart;
			mm.texture = prefabTexture;
			m.meshData.push_back(mm);
		}
		m.meshInfo = prefabMaterial;

		auto iter = prefabs.find(modelName);
		if (iter == prefabs.end())
		{
			prefabs[std::string(modelName)] = m;
		}

	}
	D3D11_SUBRESOURCE_DATA bData = { &meshes.data()[0], 0, 0 };
	CD3D11_BUFFER_DESC bDesc(meshes.size() * sizeof(MeshInfo), D3D11_BIND_VERTEX_BUFFER, D3D11_USAGE_DYNAMIC, D3D11_CPU_ACCESS_WRITE);
	creator->CreateBuffer(&bDesc, &bData, meshInstanceBuffer.GetAddressOf());
}

void ESG::D3D11RendererLogic::InitializePipeline(ID3D11Device* creator)
{
	UINT compilerFlags = D3DCOMPILE_ENABLE_STRICTNESS;
#if _DEBUG
	compilerFlags |= D3DCOMPILE_DEBUG;
#endif
	Microsoft::WRL::ComPtr<ID3DBlob> vsBlob = CompileVertexShader(creator, compilerFlags);
	Microsoft::WRL::ComPtr<ID3DBlob> vsBlobShadow = CompileShadowVertexShader(creator, compilerFlags);
	Microsoft::WRL::ComPtr<ID3DBlob> psBlob = CompilePixelShader(creator, compilerFlags);
	Microsoft::WRL::ComPtr<ID3DBlob> psBlobShadow = CompileShadowPixelShader(creator, compilerFlags);

	CreateVertexInputLayout(creator, vsBlob);
}

void ESG::D3D11RendererLogic::CreateVertexInputLayout(ID3D11Device* creator, Microsoft::WRL::ComPtr<ID3DBlob>& vsBlob)
{
	D3D11_INPUT_ELEMENT_DESC attributes[11] =
	{
		{ "POSITION",	0,	DXGI_FORMAT_R32G32B32A32_FLOAT,		0,	0,		D3D11_INPUT_PER_VERTEX_DATA,	0 },
		{ "UV",			0,	DXGI_FORMAT_R32G32B32A32_FLOAT,		0,	16,		D3D11_INPUT_PER_VERTEX_DATA,	0 },
		{ "NORMAL",		0,	DXGI_FORMAT_R32G32B32A32_FLOAT,		0,	32,		D3D11_INPUT_PER_VERTEX_DATA,	0 },
		{ "WMatrix",	0,	DXGI_FORMAT_R32G32B32A32_FLOAT,		1,	0,		D3D11_INPUT_PER_INSTANCE_DATA,	1 },
		{ "WMatrix",	1,	DXGI_FORMAT_R32G32B32A32_FLOAT,		1,	16,		D3D11_INPUT_PER_INSTANCE_DATA,	1 },
		{ "WMatrix",	2,	DXGI_FORMAT_R32G32B32A32_FLOAT,		1,	32,		D3D11_INPUT_PER_INSTANCE_DATA,	1 },
		{ "WMatrix",	3,	DXGI_FORMAT_R32G32B32A32_FLOAT,		1,	48,		D3D11_INPUT_PER_INSTANCE_DATA,	1 },
		{ "MATERIAL",	0,	DXGI_FORMAT_R32G32B32_FLOAT,		1,	64,		D3D11_INPUT_PER_INSTANCE_DATA,	1 },
		{ "MATERIAL",	1,	DXGI_FORMAT_R32_FLOAT,				1,	76,		D3D11_INPUT_PER_INSTANCE_DATA,	1 },
		{ "MATERIAL",	2,	DXGI_FORMAT_R32G32B32_FLOAT,		1,	80,		D3D11_INPUT_PER_INSTANCE_DATA,	1 },
		{ "MATERIAL",	3,	DXGI_FORMAT_R32_FLOAT,				1,	92,		D3D11_INPUT_PER_INSTANCE_DATA,	1 },
	};

	creator->CreateInputLayout(attributes, ARRAYSIZE(attributes),
		vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(),
		vertexFormat.GetAddressOf());
}

bool ESG::D3D11RendererLogic::SetupDrawcalls() // I SCREWED THIS UP MAKES SO MUCH SENSE NOW
{
	//std::weak_ptr<const GameConfig> gameConfig;
	GW::AUDIO::GAudio audioEngine;
	// create a unique entity for the renderer (just a Tag)
	// this only exists to ensure we can create systems that will run only once per frame. 
	struct RenderingSystem {}; // local definition so we control iteration counts
	game->entity("Rendering System").add<RenderingSystem>();
	// an instanced renderer is complex and needs to run additional system code once per frame
	// to do this I create 3 systems:
	// A pre-update system, that runs only once (using our Tag above)
	// An update system that iterates over all renderable components (may run multiple times)
	// A post-update system that also runs only once rendering all collected data

	// only happens once per frame
	startDraw = game->system<RenderingSystem>().kind(flecs::PreUpdate)
		.each([this](flecs::entity e, RenderingSystem& s) {
		// reset the draw counter only once per frame
		draw_counter = 0; 
		dynamicObjectPools.clear();
		dynamicObjectMeshes.clear();

		auto now = std::chrono::steady_clock::now();
		deltaTime = std::chrono::duration_cast<std::chrono::microseconds>(now - lastUpdate).count() / 1000000.0f;
		lastUpdate = now;

		frameElapsed++;
		frameTimer += deltaTime;
		if (frameTimer > 1.0f)
		{
			fps = frameElapsed / frameTimer;
			frameTimer = 0;
			frameElapsed = 0;

			std::string s = gameConfig.lock()->at("Window").at("title").as<std::string>();
			s = s.append(" | FPS: ");
			s = s.append(std::to_string(fps));
			window.SetWindowName(s.c_str());
		}

		if (GetAsyncKeyState(VK_F1) && inputTimer > 0.2f)
		{
			isPerspective = !isPerspective;
			UpdatePerspectiveRatio();
			inputTimer = 0;
		}

		if (GetAsyncKeyState(VK_F2) && inputTimer > 0.2f)
		{
			//boardTest.ChangeTile1Color({ 0, 1, 1 });
			//colors[1][5] = boardTest.tile1.GetColor();
			boardTest->SetColumnColor();
		}

		else
		{
			inputTimer = inputTimer + deltaTime > 1 ? 1 : inputTimer + deltaTime;
		}

	});
	// may run multiple times per frame, will run after startDraw
	updateDraw = game->system<Position, Name>().kind(flecs::OnUpdate)
		.each([this](flecs::entity e, Position& p, Name& n) {
		// copy all data to our instancing array
		int i = draw_counter; 

		if (Render)
		{
			std::string name = n.name;
			auto iter = prefabs.find(name);
			if (iter != prefabs.end())
			{
				instanceCounter = 0;
				MeshInstanceData temp;
				//temp.instanceStartLocation = dynamicObjectMeshes.size();
				temp.instanceStartLocation = 0;
				temp.instanceCount = 0;

				bool addPrefabMesh = true;
				auto iter = dynamicObjectPools.find(name);
				if (iter != dynamicObjectPools.end())
				{
					addPrefabMesh = false;
				}
				for (int j = 0; j < prefabs[name].meshData.size(); j++)
				{

					MeshInfo tempMesh;
					tempMesh.worldMatrix = prefabs[name].meshInfo[j].worldMatrix;
					tempMesh.worldMatrix.row4.x = p.value.x;
					tempMesh.worldMatrix.row4.y = p.value.y;
					tempMesh.worldMatrix.row4.z = p.value.z;
					//tempMesh.color = prefabs[name].meshInfo[j].color;
					if (name == "Block")
					{
						if (boardTest != nullptr)
						{
							int x = e.get<Coordinate>()->x;
							int y = e.get<Coordinate>()->y;
							if (x < boardTest->GetColumnCount() && y < boardTest->GetRowCount())
							{
								tempMesh.color = boardTest->GetTile(x, y).GetColor();
							}
						}
						

					}
					else
					{
						if (e.has<Material>())
						{
							tempMesh.color = e.get<Material>()->diffuse.value;
						}
						else
						{
							tempMesh.color = prefabs[name].meshInfo[j].color;
						}
						if (e.has<Orientation>())
						{
							tempMesh.worldMatrix.row1 = e.get<Orientation>()->value.row1;
							tempMesh.worldMatrix.row2 = e.get<Orientation>()->value.row2;
							tempMesh.worldMatrix.row3 = e.get<Orientation>()->value.row3;
						}
					}
					//tempMesh.color.x = boardTest.tile1.GetColor().r;
					//tempMesh.color.y = boardTest.tile1.GetColor().r;
					//tempMesh.color.z = boardTest.tile1.GetColor().r;

					tempMesh.speculaReflectivity = prefabs[name].meshInfo[j].speculaReflectivity;
					tempMesh.specularExponent = prefabs[name].meshInfo[j].specularExponent;
					tempMesh.transparency = prefabs[name].meshInfo[j].transparency;
					dynamicObjectMeshes[name].push_back(tempMesh);

					if (addPrefabMesh)
					{
						temp.indexStart = prefabs[name].meshData[j].indexStart;
						temp.indexCount = prefabs[name].meshData[j].indexCount;
						temp.vertexStart = prefabs[name].meshData[j].vertexStart;
						temp.texture = prefabs[name].meshData[j].texture;
						dynamicObjectPools[name].push_back(temp);
					}
				}

			}
		}

		// increment the shared draw counter but don't go over (branchless) 
		int v = static_cast<int>(Instance_Max) - static_cast<int>(draw_counter + 2);
		// if v < 0 then 0, else 1, https://graphics.stanford.edu/~seander/bithacks.html
		int sign = 1 ^ ((unsigned int)v >> (sizeof(int) * CHAR_BIT - 1)); 
		draw_counter += sign;
	});
	// runs once per frame after updateDraw
	completeDraw = game->system<RenderingSystem>().kind(flecs::PostUpdate)
		.each([this](flecs::entity e, RenderingSystem& s)
			{
				// run the rendering code just once!
				// Copy data to this frame's buffer
				//PipelineHandles curHandles = GetCurrentPipelineHandles();
				PipelineHandles curHandles;
				float clr[] = { 0, 0, 0, 1 };
				IDXGISwapChain* swap;
				d3d.GetImmediateContext((void**)&curHandles.context);
				d3d.GetRenderTargetView((void**)&curHandles.targetView);
				d3d.GetDepthStencilView((void**)&curHandles.depthStencil);
				d3d.GetSwapchain((void**)&swap);
				curHandles.context->ClearRenderTargetView(curHandles.targetView, clr);
				curHandles.context->ClearDepthStencilView(curHandles.depthStencil, D3D11_CLEAR_DEPTH, 1, 0);

				DrawDynamicObjects(curHandles);

				SetBuffers(curHandles);

				DrawShadowMap(curHandles);

				SetUpPipeline(curHandles);
				//SetSkyBox(curHandles);
				for (int i = 0; i < levelMeshInstances.size(); i++)
				{
					MeshInstanceData mesh = levelMeshInstances[i];
					curHandles.context->RSSetState(drawingRenderState.Get());

					SetTexture(mesh.texture.c_str(), curHandles, mesh.instanceStartLocation != cubeMapInstanceIndex);
					SetDepth(curHandles, mesh.instanceStartLocation != cubeMapInstanceIndex);
					if (transparentObjList.bucket_count() > 0)
					{
						auto result = transparentObjList.find(mesh.instanceStartLocation);
						if (result != transparentObjList.end())
						{
							continue;
						}
					}
					curHandles.context->DrawIndexedInstanced(mesh.indexCount, mesh.instanceCount, mesh.indexStart, mesh.vertexStart, mesh.instanceStartLocation);
				}

				//DrawTransparentObjects(curHandles);

				//swap->Present(1, 0);
				//swap->Release();
				ReleasePipelineHandles(curHandles);

			});
	// NOTE: I went with multi-system approach for the ease of passing lambdas with "this"
	// There is a built-in solution for this problem referred to as a "custom runner":
	// https://github.com/SanderMertens/flecs/blob/master/examples/cpp/systems/custom_runner/src/main.cpp
	// The negative is that it requires the use of a C callback which is less flexibe vs the lambda
	// you could embed what you need in the ecs and use a lookup to get it but I think that is less clean
	
	// all drawing operations have been setup
	return true;
}

void ESG::D3D11RendererLogic::DrawDynamicObjects(PipelineHandles& handler)
{
	D3D11_MAPPED_SUBRESOURCE subSource;
	subSource = { 0 };
	handler.context->Map(sceneBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &subSource);
	sceneData.viewMatrix = viewMatrix;
	memcpy_s(subSource.pData, sizeof(sceneData), &sceneData, sizeof(sceneData));
	handler.context->Unmap(sceneBuffer.Get(), 0);
	SetUpPipeline(handler);


	for (auto model : dynamicObjectPools)
	{
		std::vector<MeshInfo> tempInfos = dynamicObjectMeshes[model.first];
		ID3D11Device* creator;
		d3d.GetDevice((void**)&creator);

		Microsoft::WRL::ComPtr<ID3D11Buffer> tempBuffer;

		D3D11_SUBRESOURCE_DATA bData = { &tempInfos.data()[0], 0, 0 };
		CD3D11_BUFFER_DESC bDesc(tempInfos.size() * sizeof(MeshInfo), D3D11_BIND_VERTEX_BUFFER, D3D11_USAGE_DYNAMIC, D3D11_CPU_ACCESS_WRITE);
		creator->CreateBuffer(&bDesc, &bData, tempBuffer.GetAddressOf());

		const UINT strides[2] = { sizeof(float) * 12, sizeof(MeshInfo) };
		const UINT offsets[2] = { 0, 0 };
		ID3D11Buffer* const buffs[2] = { vertexBuffer.Get(), tempBuffer.Get() };
		handler.context->IASetVertexBuffers(0, ARRAYSIZE(buffs), buffs, strides, offsets);

		for (int i = 0; i < model.second.size(); i++)
		{
			MeshInstanceData mesh = model.second[i];
			SetTexture(mesh.texture.c_str(), handler, true);
			SetDepth(handler, true);
			if (transparentObjList.bucket_count() > 0)
			{
				auto result = transparentObjList.find(mesh.instanceStartLocation);
				if (result != transparentObjList.end())
				{
					continue;
				}
			}
			handler.context->DrawIndexedInstanced(mesh.indexCount, tempInfos.size(), mesh.indexStart, mesh.vertexStart, 0);
		}
	}
}

void ESG::D3D11RendererLogic::DrawShadowMap(PipelineHandles& handler)
{
	handler.context->RSSetViewports(1, &shadowViewport);

	const UINT strides[2] = { sizeof(float) * 12, sizeof(MeshInfo) };
	const UINT offsets[2] = { 0, 0 };
	ID3D11Buffer* const buffs[2] = { vertexBuffer.Get(), meshInstanceBuffer.Get() };
	handler.context->IASetVertexBuffers(0, ARRAYSIZE(buffs), buffs, strides, offsets);

	handler.context->IASetIndexBuffer(indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);
	handler.context->IASetInputLayout(vertexFormat.Get());
	handler.context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	handler.context->VSSetShader(shadowVertexShader.Get(), nullptr, 0);
	handler.context->PSSetShader(nullptr, nullptr, 0);

	ID3D11ShaderResourceView* nullResource[2] = { nullptr, nullptr };
	handler.context->PSSetShaderResources(0, 2, nullResource);

	ID3D11RenderTargetView* renderTargets[1] = { nullptr };
	handler.context->OMSetRenderTargets(
		0,
		renderTargets,
		shadowDepthView.Get()
	);
	handler.context->OMSetDepthStencilState(depthStencilStateLeq.Get(), 0);

	handler.context->ClearDepthStencilView(shadowDepthView.Get(), D3D11_CLEAR_DEPTH, 1.0f, 0);
	ID3D11Buffer* const buffs1[] = { sceneBuffer.Get() };
	handler.context->VSSetConstantBuffers(0, ARRAYSIZE(buffs1), buffs1);

	handler.context->RSSetState(shadowRenderState.Get());

	for (int i = 0; i < levelMeshInstances.size(); i++)
	{

		MeshInstanceData mesh = levelMeshInstances[i];
		if (mesh.instanceStartLocation == cubeMapInstanceIndex)
		{
			continue;
		}

		handler.context->DrawIndexedInstanced(mesh.indexCount, mesh.instanceCount, mesh.indexStart, mesh.vertexStart, mesh.instanceStartLocation);
	}

	for (auto model : dynamicObjectPools)
	{
		std::vector<MeshInfo> tempInfos = dynamicObjectMeshes[model.first];
		ID3D11Device* creator;
		d3d.GetDevice((void**)&creator);

		Microsoft::WRL::ComPtr<ID3D11Buffer> tempBuffer;

		D3D11_SUBRESOURCE_DATA bData = { &tempInfos.data()[0], 0, 0 };
		CD3D11_BUFFER_DESC bDesc(tempInfos.size() * sizeof(MeshInfo), D3D11_BIND_VERTEX_BUFFER, D3D11_USAGE_DYNAMIC, D3D11_CPU_ACCESS_WRITE);
		creator->CreateBuffer(&bDesc, &bData, tempBuffer.GetAddressOf());

		const UINT strides[2] = { sizeof(float) * 12, sizeof(MeshInfo) };
		const UINT offsets[2] = { 0, 0 };
		ID3D11Buffer* const buffs[2] = { vertexBuffer.Get(), tempBuffer.Get() };
		handler.context->IASetVertexBuffers(0, ARRAYSIZE(buffs), buffs, strides, offsets);

		for (int i = 0; i < model.second.size(); i++)
		{
			MeshInstanceData mesh = model.second[i];
			handler.context->DrawIndexedInstanced(mesh.indexCount, tempInfos.size(), mesh.indexStart, mesh.vertexStart, 0);
		}
	}
}

void ESG::D3D11RendererLogic::SetBuffers(PipelineHandles& handler)
{
	D3D11_MAPPED_SUBRESOURCE subSource;

	subSource = { 0 };
	handler.context->Map(sceneBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &subSource);
	sceneData.viewMatrix = viewMatrix;
	memcpy_s(subSource.pData, sizeof(sceneData), &sceneData, sizeof(sceneData));
	handler.context->Unmap(sceneBuffer.Get(), 0);

	subSource = { 0 };
	handler.context->Map(meshInstanceBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &subSource);
	memcpy_s(subSource.pData, meshes.size() * sizeof(MeshInfo), &meshes.data()[0], meshes.size() * sizeof(MeshInfo));
	handler.context->Unmap(meshInstanceBuffer.Get(), 0);
}

void ESG::D3D11RendererLogic::SetUpPipeline(PipelineHandles handles)
{
	ID3D11RenderTargetView* const views[] = { handles.targetView };
	handles.context->OMSetRenderTargets(ARRAYSIZE(views), views, handles.depthStencil);

	const UINT strides[2] = { sizeof(float) * 12, sizeof(MeshInfo) };
	const UINT offsets[2] = { 0, 0 };
	ID3D11Buffer* const buffs[2] = { vertexBuffer.Get(), meshInstanceBuffer.Get() };
	handles.context->IASetVertexBuffers(0, ARRAYSIZE(buffs), buffs, strides, offsets);
	
	handles.context->VSSetShader(vertexShader.Get(), nullptr, 0);
	handles.context->PSSetShader(pixelShader.Get(), nullptr, 0);

	handles.context->RSSetState(drawingRenderState.Get());
	handles.context->RSSetViewports(1, &renderViewPort);

	ID3D11Buffer* const buffs1[] = { sceneBuffer.Get() };
	handles.context->VSSetConstantBuffers(0, ARRAYSIZE(buffs1), buffs1);

	ID3D11Buffer* const buffs4[] = { meshBuffer.Get() };
	handles.context->VSSetConstantBuffers(1, ARRAYSIZE(buffs4), buffs4);

	ID3D11Buffer* const buffs2[] = { sceneBuffer.Get() };
	handles.context->PSSetConstantBuffers(0, ARRAYSIZE(buffs2), buffs2);

	ID3D11Buffer* const buffs3[] = { meshBuffer.Get() };
	handles.context->PSSetConstantBuffers(1, ARRAYSIZE(buffs3), buffs3);

	handles.context->PSSetSamplers(0, 1, samplerState.GetAddressOf());
	handles.context->PSSetSamplers(1, 1, shadowComparisonSampler.GetAddressOf());


	float factor[4] = { 0, 0, 0, 0 };
	UINT sampleMask = 0xffffffff;
	handles.context->OMSetBlendState(blendState, factor, sampleMask);


	handles.context->IASetIndexBuffer(indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);

	handles.context->IASetInputLayout(vertexFormat.Get());
	handles.context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}

ESG::D3D11RendererLogic::PipelineHandles ESG::D3D11RendererLogic::GetCurrentPipelineHandles()
{
	PipelineHandles retval;
	GW::GReturn gr;
	gr = d3d.GetImmediateContext((void**)&retval.context);
	gr = d3d.GetRenderTargetView((void**)&retval.targetView);
	//if (gr == GW::GReturn::FAILURE)
	//{
	//	GW::GReturn gr;
	//	gr = d3d.ResetBuffer();
	//	gr = d3d.GetRenderTargetView((void**)&retval.targetView);
	//}

	gr = d3d.GetDepthStencilView((void**)&retval.depthStencil);
	return retval;
}

void  ESG::D3D11RendererLogic::SetDepth(PipelineHandles& handler, bool shouldUseDepth)
{
	D3D11_MAPPED_SUBRESOURCE subSource;
	handler.context->OMSetDepthStencilState(depthStencilStateLeq.Get(), 0);
	if (shouldUseDepth)
	{
		meshData.useDepth = 1;
	}
	else
	{
		meshData.useDepth = 0;
	}
	subSource = { 0 };
	handler.context->Map(meshBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &subSource);
	memcpy_s(subSource.pData, sizeof(meshData), &meshData, sizeof(meshData));
	handler.context->Unmap(meshBuffer.Get(), 0);
}

void  ESG::D3D11RendererLogic::SetTexture(std::wstring texturePath, PipelineHandles& handler, bool shouldUseLight)
{
	HRESULT hr = E_NOTIMPL;
	ID3D11Device* creator;
	d3d.GetDevice((void**)&creator);


	if (texturePath.size() > 0)
	{
		auto result = textures.find(texturePath.c_str());
		if (result != textures.end())
		{
			shaderResourceView = result->second;
		}
		else
		{
			Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> tempView;
			hr = DirectX::CreateDDSTextureFromFile(creator, texturePath.c_str(), nullptr, tempView.GetAddressOf());
			textures.insert({ texturePath.c_str(), tempView });
			shaderResourceView = tempView;
		}
	}
	else
	{
		shaderResourceView.Reset();
	}


	//shaderResourceView = tempView;
	handler.context->PSSetShaderResources(0, 1, shaderResourceView.GetAddressOf());
	handler.context->PSSetShaderResources(1, 1, shadowResourceView.GetAddressOf());

	if (shouldUseLight)
	{

		if (meshData.useLight == 0)
		{
			D3D11_MAPPED_SUBRESOURCE subSource;

			subSource = { 0 };
			handler.context->Map(meshBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &subSource);
			meshData.useLight = 1;
			memcpy_s(subSource.pData, sizeof(meshData), &meshData, sizeof(meshData));
			handler.context->Unmap(meshBuffer.Get(), 0);
		}
	}
	else
	{

		D3D11_MAPPED_SUBRESOURCE subSource;

		subSource = { 0 };
		handler.context->Map(meshBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &subSource);
		meshData.useLight = 0;
		memcpy_s(subSource.pData, sizeof(meshData), &meshData, sizeof(meshData));
		handler.context->Unmap(meshBuffer.Get(), 0);
	}
}

void ESG::D3D11RendererLogic::UpdatePerspectiveRatio()
{
	float ratio = 0;
	d3d.GetAspectRatio(ratio);

	window.GetClientWidth(screenWidth);
	window.GetClientHeight(screenHeight);

	float width = 0;
	float height = 0;

	if (screenWidth * 0.5625f <= screenHeight)
	{
		width = screenWidth;
		height = screenWidth * 0.5625f;
		renderViewPort.TopLeftX = 0;
		renderViewPort.TopLeftY = (screenHeight - height) / 2;
	}
	else
	{
		height = screenHeight;
		width = screenHeight * 1.778f;
		renderViewPort.TopLeftX = (screenWidth - width) / 2;
		renderViewPort.TopLeftY = 0;
	}

	renderViewPort.Height = height;
	renderViewPort.Width = width;

	//renderViewPort.Width = screenWidth;
	//renderViewPort.Height = screenHeight;

	if (isPerspective)
	{
		GW::MATH::GMatrix::ProjectionDirectXLHF(G2D_DEGREE_TO_RADIAN_F(83), ratio, zNear, zFar, sceneData.projectionMatrix);
	}
	else
	{
		//sceneData.projectionMatrix.row1 = { 2.0f / (orthogonalCamSize * ratio), 0, 0, 0 };
		//sceneData.projectionMatrix.row2 = { 0, 2.0f / orthogonalCamSize, 0, 0 };
		//sceneData.projectionMatrix.row1 = { 2.0f / (orthogonalCamSize), 0, 0, 0 };
		//sceneData.projectionMatrix.row2 = { 0, 2.0f / (orthogonalCamSize * (9.0f / 16)), 0, 0 };
		//sceneData.projectionMatrix.row3 = { 0, 0, 1.0f / (zFar - zNear), 0 };
		//sceneData.projectionMatrix.row4 = { 0, 0, zNear / (zNear - zFar), 1 };

		if (boardTest)
		{
			float multiplier = boardTest->GetColumnCount() > boardTest->GetRowCount() ?
				(boardTest->GetColumnCount() + 2) * 2 / 84.0f :
				(boardTest->GetRowCount() + 2) * 2 / 84.0f;
			sceneData.projectionMatrix.row1 = { 2.0f / (orthogonalCamSize * multiplier), 0, 0, 0 };
			sceneData.projectionMatrix.row2 = { 0, 2.0f / (orthogonalCamSize * multiplier * (9.0f / 16)), 0, 0 };
			sceneData.projectionMatrix.row3 = { 0, 0, 1.0f / (zFar - zNear), 0 };
			sceneData.projectionMatrix.row4 = { 0, 0, zNear / (zNear - zFar), 1 };
		}
		else
		{
			sceneData.projectionMatrix.row1 = { 2.0f / (orthogonalCamSize * 0.5f), 0, 0, 0 };
			sceneData.projectionMatrix.row2 = { 0, 2.0f / (orthogonalCamSize * 0.5f * (9.0f / 16)), 0, 0 };
			sceneData.projectionMatrix.row3 = { 0, 0, 1.0f / (zFar - zNear), 0 };
			sceneData.projectionMatrix.row4 = { 0, 0, zNear / (zNear - zFar), 1 };
		}

	}
	
}

std::string ESG::D3D11RendererLogic::ReadFileIntoString(const char* filePath)
{
	std::string output;
	unsigned int stringLength = 0;
	GW::SYSTEM::GFile file;

	file.Create();
	file.GetFileSize(filePath, stringLength);

	if (stringLength > 0 && +file.OpenBinaryRead(filePath))
	{
		output.resize(stringLength);
		file.Read(&output[0], stringLength);
	}
	else
		std::cout << "ERROR: File \"" << filePath << "\" Not Found!" << std::endl;

	return output;
}

void ESG::D3D11RendererLogic::ReleasePipelineHandles(PipelineHandles toRelease)
{
	toRelease.depthStencil->Release();
	toRelease.targetView->Release();
	toRelease.context->Release();
}

void ESG::D3D11RendererLogic::UpdateBoard()
{
	boardTest = level->GetBoard();
}