#include "UIRenderer.h"

bool ESG::UIRenderer::Init(std::shared_ptr<flecs::world> _game,
	std::weak_ptr<const GameConfig> _gameConfig,
	GW::GRAPHICS::GDirectX11Surface _d3d,
	GW::SYSTEM::GWindow _window
)
{
	// save a handle to the ECS & game settings
	game = _game;
	gameConfig = _gameConfig;

	InitializeVars(_window, _d3d);
	viewport = { 0.0f, 0.0f, 0, 0, 0.0f, 1.0f };
	SetupDrawcalls();
	// GVulkanSurface will inform us when to release any allocated resources
	//shutdown.Create(d3d, [&]() {
	//	if (+shutdown.Find(GW::GRAPHICS::GVulkanSurface::Events::RELEASE_RESOURCES, true)) {
	//		boardTest->~Board(); // unlike D3D we must be careful about destroy timing
	//	}
	//}); 
	return true;
}

void ESG::UIRenderer::InitializeVars(GW::SYSTEM::GWindow _win, GW::GRAPHICS::GDirectX11Surface _d3d)
{
	win = _win;
	d3d = _d3d;
	ID3D11Device* creator = nullptr;
	d3d.GetDevice((void**)&creator);

	auto r = inputProxy.Create(win);

	// most directx 11 device (creator) functions return an error code
	// this variable is used to help debug issues in relation to creation calls
	HRESULT hr = E_NOTIMPL;

	{
		// array of floats representing the information for the quad
		// first two values are the position [x,y]
		// next two values are the uvs [u,v]
		float verts[] =
		{
			-1.0f,  1.0f, 0.0f, 0.0f,		//[x,y,u,v]
			 1.0f,  1.0f, 1.0f, 0.0f,
			-1.0f, -1.0f, 0.0f, 1.0f,
			 1.0f, -1.0f, 1.0f, 1.0f
		};

		// vertex buffer creation
		D3D11_SUBRESOURCE_DATA vbData = { verts, 0, 0 };
		CD3D11_BUFFER_DESC vbDesc(sizeof(verts), D3D11_BIND_VERTEX_BUFFER);
		hr = creator->CreateBuffer(&vbDesc, &vbData, vertexBuffer.GetAddressOf());

		// array of unsigned ints representing the information for ordering our vertices
		// into the shape of a quad (square)
		unsigned int indices[] =
		{
			0, 1, 2,
			1, 3, 2
		};
		// index buffer creation
		D3D11_SUBRESOURCE_DATA ibData = { indices, 0, 0 };
		CD3D11_BUFFER_DESC ibDesc(sizeof(indices), D3D11_BIND_INDEX_BUFFER);
		hr = creator->CreateBuffer(&ibDesc, &ibData, indexBuffer.GetAddressOf());
	}

	{
		// this section is where the vertex shader and pixel shader are being compiled into
		// directx 11 interface objects

		// flags for compiling shaders
		UINT compilerFlags = D3DCOMPILE_ENABLE_STRICTNESS;
#if _DEBUG
		compilerFlags |= D3DCOMPILE_DEBUG;
#endif
		// this block of code will compile your vertex shader
		Microsoft::WRL::ComPtr<ID3DBlob> vsBlob, errors;
		if (SUCCEEDED(D3DCompile(vertexShaderSource, strlen(vertexShaderSource),
			nullptr, nullptr, nullptr, "main", "vs_4_0", compilerFlags, 0,
			vsBlob.GetAddressOf(), errors.GetAddressOf())))
		{
			// here we create the directx11 interface object for a vertex shader
			hr = creator->CreateVertexShader(vsBlob->GetBufferPointer(),
				vsBlob->GetBufferSize(), nullptr, vertexShader.GetAddressOf());
		}
		else
		{
			// report some errors if the compilation failed
			std::cout << (char*)errors->GetBufferPointer() << std::endl;
		}

		// this block of code will compile your pixel shader
		Microsoft::WRL::ComPtr<ID3DBlob> psBlob; errors.Reset();
		if (SUCCEEDED(D3DCompile(pixelShaderSource, strlen(pixelShaderSource),
			nullptr, nullptr, nullptr, "main", "ps_4_0", compilerFlags, 0,
			psBlob.GetAddressOf(), errors.GetAddressOf())))
		{
			// here we create the directx11 interface object for a pixel shader
			hr = creator->CreatePixelShader(psBlob->GetBufferPointer(),
				psBlob->GetBufferSize(), nullptr, pixelShader.GetAddressOf());
		}
		else
		{
			// report some errors if the compilation failed
			std::cout << (char*)errors->GetBufferPointer() << std::endl;
		}
		// input layout creation
		// this describes how the gpu organizes the information being sent to the vertex shader
		// in this sample we use a layout of 2 floats for a position and 2 floats for a texture coordinate
		D3D11_INPUT_ELEMENT_DESC format[] =
		{
			{ "POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 }
		};

		// create the directx 11 interface object for the input layout
		hr = creator->CreateInputLayout(format, ARRAYSIZE(format),
			vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(),
			vertexFormat.GetAddressOf());
	}

	{
		// creation of the blending state
		// this is used to alpha blend objects with transparency
		CD3D11_BLEND_DESC blendDesc = CD3D11_BLEND_DESC(CD3D11_DEFAULT());
		blendDesc.RenderTarget[0].BlendEnable = true;
		blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
		blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
		blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_SRC_ALPHA;
		blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
		blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
		hr = creator->CreateBlendState(&blendDesc, blendState.GetAddressOf());

		// creation of the depth stencil state
		// this is used to blend with objects when they are on the same z-plane
		// the depth function needs to be set to less_equal instead of less
		CD3D11_DEPTH_STENCIL_DESC depthStencilDesc = CD3D11_DEPTH_STENCIL_DESC(CD3D11_DEFAULT());
		depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
		hr = creator->CreateDepthStencilState(&depthStencilDesc, depthStencilState.GetAddressOf());

		CD3D11_RASTERIZER_DESC rasterizerDesc = CD3D11_RASTERIZER_DESC(CD3D11_DEFAULT());
		rasterizerDesc.ScissorEnable = true;
		hr = creator->CreateRasterizerState(&rasterizerDesc, rasterizerState.GetAddressOf());
	}

	{
		// when loading a texture from disk to an interface object for directx 11
		// we use this function call "CreateDDSTextureFromFile"
		// this requires a wide string as a parameter for the file path
		// the shaderResourceView is a directx 11 interface object that points to the texture information on the gpu

		// an array to store all of the texture names
		// this makes looping over and creating shader resource views easier
		std::wstring texture_names[] =
		{
			//L"greendragon.dds",
			//L"HUD_Sharp_backplate.dds",
			//L"Health_left.dds",
			//L"Health_right.dds",
			//L"Mana_left.dds",
			//L"Mana_right.dds",
			//L"Stamina_backplate.dds",
			//L"Stamina.dds",
			//L"Center_top.dds",
			L"BG.dds",
			L"Box.dds",
			L"Box.dds",
			L"font_consolas_32.dds"
		};

		// loop used for creating shader resource views
		for (size_t i = 0; i < ARRAYSIZE(texture_names); i++)
		{
			// create a wide string to store the file path and file name
			std::wstring texturePath = LTEXTURES_PATH;
			texturePath += texture_names[i];
			// load texture from disk 
			hr = DirectX::CreateDDSTextureFromFile(creator, texturePath.c_str(), nullptr, shaderResourceView[i].GetAddressOf());
		}

		// samplerStates are needed when using textures
		// this is for filtering the texture
		// some options are bilinear, trilinear, anisotropic, etc..
		CD3D11_SAMPLER_DESC samp_desc = CD3D11_SAMPLER_DESC(CD3D11_DEFAULT());
		hr = creator->CreateSamplerState(&samp_desc, samplerState.GetAddressOf());
	}

	{
		// this is where we create the constant buffer
		// it is used to store constant data for each draw call
		// we will use this to send sprite data to the vertex shader
		D3D11_SUBRESOURCE_DATA cbData = { &constantBufferData, 0, 0 };
		// DEFAULT usage lets us use UpdateSubResource
		// DYNAMIC usage lets us use Map / Unmap
		CD3D11_BUFFER_DESC cbDesc(sizeof(constantBufferData), D3D11_BIND_CONSTANT_BUFFER);
		hr = creator->CreateBuffer(&cbDesc, &cbData, constantBuffer.GetAddressOf());
	}

	{
		// store the current width and height of the client's window
		win.GetClientWidth(screenWidth);
		win.GetClientHeight(screenHeight);

		// intialize our sprite's information
		//Sprite bgSprite;
		//bgSprite.SetName("BG");
		//bgSprite.SetPosition(-1.0f, 1.0f);
		//bgSprite.SetScale(2.0f, 2.0f);
		//bgSprite.SetDepth(1.0f);
		//bgSprite.SetTextureIndex(TEXTURE_ID::BG);
		//bgSprite.SetScissorRect({ 0, 0, (float)screenWidth, (float)screenHeight });
		//hud.push_back(bgSprite);

		//insert the greendragon sprite into the hud vector

		// load a hud.xml file that contains all of the hud information
		// [sprite data]
		std::string filepath = XML_PATH;
		filepath += "hud.xml";
		HUD xml_items = LoadHudFromXML(filepath);
		// insert the xml items into the hud vector
		hud.insert(hud.end(), xml_items.begin(), xml_items.end());

		// sorting lambda based on depth of sprites
		auto sortfunc = [=](const Sprite& a, const Sprite& b)
		{
			return a.GetDepth() > b.GetDepth();
		};
		// sort the hud from furthest to closest
		std::sort(hud.begin(), hud.end(), sortfunc);
	}

	{
		// font loading
		// credit for generating font texture
		// https://evanw.github.io/font-texture-generator/
		std::string filepath = XML_PATH;
		filepath += "font_consolas_32.xml";
		bool success = consolas32.LoadFromXML(filepath);

		// setting up the static text object with information
		// keep in mind the position will always be the center of the text
		scoreTextStatic = Text();
		scoreTextStatic.SetText("SCORE");
		scoreTextStatic.SetFont(&consolas32);
		scoreTextStatic.SetPosition(-0.85f, 0.75f);
		scoreTextStatic.SetScale(0.85f, 0.85f);
		scoreTextStatic.SetRotation(0.0f);
		scoreTextStatic.SetDepth(0.01f);
		// update will create the vertices so they will be ready to use
		// for static text this only needs to be done one time
		scoreTextStatic.Update(screenWidth, screenHeight);

		nextTextStatic = Text();
		nextTextStatic.SetText("NEXT");
		nextTextStatic.SetFont(&consolas32);
		nextTextStatic.SetPosition(-0.85f, 0.45f);
		nextTextStatic.SetScale(0.85f, 0.85f);
		nextTextStatic.SetRotation(0.0f);
		nextTextStatic.SetDepth(0.01f);
		nextTextStatic.Update(screenWidth, screenHeight);

		bagTextStatic = Text();
		bagTextStatic.SetText("BAG");
		bagTextStatic.SetFont(&consolas32);
		bagTextStatic.SetPosition(-0.85f, -0.05f);
		bagTextStatic.SetScale(0.85f, 0.85f);
		bagTextStatic.SetRotation(0.0f);
		bagTextStatic.SetDepth(0.01f);
		bagTextStatic.Update(screenWidth, screenHeight);

		// vertex buffer creation for the staticText
		auto& staticVerts = scoreTextStatic.GetVertices();
		D3D11_SUBRESOURCE_DATA svbData = { staticVerts.data(), 0, 0 };
		CD3D11_BUFFER_DESC svbDesc(sizeof(TextVertex) * staticVerts.size(), D3D11_BIND_VERTEX_BUFFER);
		hr = creator->CreateBuffer(&svbDesc, &svbData, vertexBufferStaticText.GetAddressOf());

		// setting up the dynamic text object with information
		// keep in mind the position will always be the center of the text
		scoreTextDynamic = Text();
		scoreTextDynamic.SetText("0");
		scoreTextDynamic.SetFont(&consolas32);
		scoreTextDynamic.SetPosition(-0.85f, 0.65f);
		scoreTextDynamic.SetScale(0.75f, 0.75f);
		scoreTextDynamic.SetRotation(0.0f);
		scoreTextDynamic.SetDepth(0.01f);


		CD3D11_BUFFER_DESC dvbDesc(sizeof(TextVertex) * 6 * 5000, D3D11_BIND_VERTEX_BUFFER, D3D11_USAGE_DYNAMIC, D3D11_CPU_ACCESS_WRITE);
		hr = creator->CreateBuffer(&dvbDesc, nullptr, vertexBufferDynamicText.GetAddressOf());
	}


	// free temporary handle
	creator->Release();
}
void ESG::UIRenderer::SetupDrawcalls()
{
	std::weak_ptr<const GameConfig> gameConfig;
	struct UISystem {};
	game->entity("UI System").add<UISystem>();
	startDraw = game->system<UISystem>().kind(flecs::PreUpdate)
		.each([this](flecs::entity e, UISystem& s)
			{

			});
	completeDraw = game->system<UISystem>().kind(flecs::PostFrame)
		.each([this](flecs::entity e, UISystem& s)
			{
				if (Rendering)
				{
					Update();
					// grab the context & render target
					ID3D11DeviceContext* con;
					ID3D11RenderTargetView* view;
					ID3D11DepthStencilView* depth;
					d3d.GetImmediateContext((void**)&con);
					d3d.GetRenderTargetView((void**)&view);
					d3d.GetDepthStencilView((void**)&depth);

					// setup the pipeline
					ID3D11RenderTargetView* const views[] = { view };
					con->OMSetRenderTargets(ARRAYSIZE(views), views, depth);
					// set the blend state in order to use transparency
					con->OMSetBlendState(blendState.Get(), NULL, 0xFFFFFFFF);
					// set the depth stencil state for depth comparison [useful for transparency with the hud objects]
					con->OMSetDepthStencilState(depthStencilState.Get(), 0xFFFFFFFF);
					// set the rasterization state for use with the scissor rectangle
					con->RSSetState(rasterizerState.Get());

					const UINT strides[] = { sizeof(float) * 4 };
					const UINT offsets[] = { 0 };
					ID3D11Buffer* const buffs[] = { vertexBuffer.Get() };
					// set the vertex buffer to the pipeline
					con->IASetVertexBuffers(0, ARRAYSIZE(buffs), buffs, strides, offsets);
					con->IASetIndexBuffer(indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);
					con->VSSetShader(vertexShader.Get(), nullptr, 0);
					con->PSSetShader(pixelShader.Get(), nullptr, 0);
					con->IASetInputLayout(vertexFormat.Get());
					// set the topology
					con->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
					// set and update the constant buffer (cb)
					con->VSSetConstantBuffers(0, 1, constantBuffer.GetAddressOf());

					float ratio = 0;
					d3d.GetAspectRatio(ratio);
					// loop through all of the hud items and draw each one
					for (size_t i = 0; i < hud.size(); i++)
					{
						// store a constant reference to the current hud item
						//const Sprite& current = hud[i];
						Sprite current = hud[i];
						// update the constant buffer data with the sprite's information
						//current.SetScale(current.GetScale().x , current.GetScale().y* ratio);/////////-------------------------------------------
						//if (!std::strcmp(current.GetName().c_str(), "BG"))
						//{
						//	continue;
						//}
						constantBufferData = UpdateSpriteConstantBufferData(current);
						// set the sprite's scissor rect
						auto scissor = current.GetScissorRect();
						D3D11_RECT rect = { (LONG)scissor.min.x, (LONG)scissor.min.y, (LONG)scissor.max.x, (LONG)scissor.max.y };
						con->RSSetScissorRects(1, &rect);
						// update the constant buffer with the current sprite's data
						con->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &constantBufferData, 0, 0);
						// set a texture (srv) and sampler to the pixel shader
						con->PSSetShaderResources(0, 1, shaderResourceView[i].GetAddressOf());
						con->PSSetSamplers(0, 1, samplerState.GetAddressOf());
						// now we can draw
						con->DrawIndexed(6, 0, 0);
					}

					con->UpdateSubresource(vertexBufferStaticText.Get(), 0, nullptr, scoreTextStatic.GetVertices().data(), 0, 0);
					// set the vertex buffer for the static text
					con->IASetVertexBuffers(0, 1, vertexBufferStaticText.GetAddressOf(), strides, offsets);
					// change the topology to a triangle list
					con->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
					// update the constant buffer data for the text
					constantBufferData = UpdateTextConstantBufferData(scoreTextStatic);
					// bind the texture used for rendering the font
					con->PSSetShaderResources(0, 1, shaderResourceView[TEXTURE_ID::FONT_CONSOLAS].GetAddressOf());
					// update the constant buffer with the text's data
					con->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &constantBufferData, 0, 0);
					// draw the static text using the number of vertices
					con->Draw(scoreTextStatic.GetVertices().size(), 0);

					con->UpdateSubresource(vertexBufferStaticText.Get(), 0, nullptr, nextTextStatic.GetVertices().data(), 0, 0);
					constantBufferData = UpdateTextConstantBufferData(nextTextStatic);
					// bind the texture used for rendering the font
					con->PSSetShaderResources(0, 1, shaderResourceView[TEXTURE_ID::FONT_CONSOLAS].GetAddressOf());
					// update the constant buffer with the text's data
					con->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &constantBufferData, 0, 0);
					// draw the static text using the number of vertices
					con->Draw(nextTextStatic.GetVertices().size(), 0);

					con->UpdateSubresource(vertexBufferStaticText.Get(), 0, nullptr, bagTextStatic.GetVertices().data(), 0, 0);
					constantBufferData = UpdateTextConstantBufferData(bagTextStatic);
					// bind the texture used for rendering the font
					con->PSSetShaderResources(0, 1, shaderResourceView[TEXTURE_ID::FONT_CONSOLAS].GetAddressOf());
					// update the constant buffer with the text's data
					con->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &constantBufferData, 0, 0);
					// draw the static text using the number of vertices
					con->Draw(bagTextStatic.GetVertices().size(), 0);


					// set the vertex buffer for the static text
					con->IASetVertexBuffers(0, 1, vertexBufferDynamicText.GetAddressOf(), strides, offsets);
					// change the topology to a triangle list
					con->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
					// update the constant buffer data for the text
					constantBufferData = UpdateTextConstantBufferData(scoreTextDynamic);
					// bind the texture used for rendering the font
					con->PSSetShaderResources(0, 1, shaderResourceView[TEXTURE_ID::FONT_CONSOLAS].GetAddressOf());
					// update the constant buffer with the text's data
					con->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &constantBufferData, 0, 0);
					// draw the static text using the number of vertices
					con->Draw(scoreTextDynamic.GetVertices().size(), 0);


					// release temp handles
					depth->Release();
					view->Release();
					con->Release();
				}
				
			});


}
ESG::UIRenderer::~UIRenderer()
{
	// ComPtr will auto release so nothing to do here 
}

void ESG::UIRenderer::Update()
{
	ID3D11DeviceContext* con = nullptr;
	d3d.GetImmediateContext((void**)&con);
	// store the client's width and height
	win.GetClientWidth(screenWidth);
	win.GetClientHeight(screenHeight);

	float width = 0;
	float height = 0;

	if (screenWidth * 0.5625f <= screenHeight)
	{
		width = screenWidth;
		height = screenWidth * 0.5625f;
		viewport.TopLeftX = 0;
		viewport.TopLeftY = (screenHeight - height) / 2;
	}
	else
	{
		height = screenHeight;
		width = screenHeight * 1.778f;
		viewport.TopLeftX = (screenWidth - width) / 2;
		viewport.TopLeftY = 0;
	}

	viewport.Height = height;
	viewport.Width = width;

	//Update all sprite scissor size
	for (int i = 0; i < hud.size(); i++)
	{
		auto scissor_rect = hud[i].GetScissorRect();
		scissor_rect.max.x = viewport.TopLeftX + width;
		scissor_rect.max.y = viewport.TopLeftY + height;
		scissor_rect.min.x = 0;
		scissor_rect.min.y = 0;
		hud[i].SetScissorRect(scissor_rect);
	}


	float tempScore = std::stof(scoreTextDynamic.GetText());
	if (GetAsyncKeyState(VK_LEFT))
	{
		tempScore = tempScore - 1 < 0 ? 0 : tempScore - 1;
	}
	if (GetAsyncKeyState(VK_RIGHT))
	{
		tempScore++;
	}

	// update the viewport for the render target
	//viewport = { 0.0f, 0.0f, (float)screenWidth, (float)screenHeight, 0.0f, 1.0f };
	con->RSSetViewports(1, &viewport);
	// store the total elapsed time
	static auto start = std::chrono::steady_clock::now();
	double elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();

	// store the state of each key in an array of key states
	float states[256] = { 0 };
	for (size_t i = 0; i < ARRAYSIZE(states); i++)
	{
		// poll each key to see their states
		inputProxy.GetState(G_KEY_UNKNOWN + i, states[i]);
	}
	
	scoreTextDynamic.SetText(std::to_string((int)round(tempScore)));
	// update the dynamic text so we create the vertices
	scoreTextDynamic.Update(width * (800.0f / width), height * (450.0f / height));
	// upload the new information to the vertex buffer using map / unmap
	const auto& verts = scoreTextDynamic.GetVertices();
	D3D11_MAPPED_SUBRESOURCE msr = { 0 };
	con->Map(vertexBufferDynamicText.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);
	memcpy(msr.pData, verts.data(), sizeof(TextVertex) * verts.size());
	con->Unmap(vertexBufferDynamicText.Get(), 0);

	con->Release();
}

std::vector<Sprite>	ESG::UIRenderer::LoadHudFromXML(std::string filepath)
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
		UINT tid = atoi(current->FindAttribute("textureID")->Value());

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

ESG::UIRenderer::SPRITE_DATA ESG::UIRenderer::UpdateSpriteConstantBufferData(const Sprite& s)
{
	SPRITE_DATA temp = { 0 };
	temp.pos_scale.x = s.GetPosition().x;
	temp.pos_scale.y = s.GetPosition().y;
	temp.pos_scale.z = s.GetScale().x;
	temp.pos_scale.w = s.GetScale().y;
	temp.rotation_depth.x = s.GetRotation();
	temp.rotation_depth.y = s.GetDepth();
	return temp;
}
ESG::UIRenderer::SPRITE_DATA ESG::UIRenderer::UpdateTextConstantBufferData(const Text& s)
{
	SPRITE_DATA temp = { 0 };
	temp.pos_scale.x = s.GetPosition().x;
	temp.pos_scale.y = s.GetPosition().y;
	temp.pos_scale.z = s.GetScale().x;
	temp.pos_scale.w = s.GetScale().y;
	temp.rotation_depth.x = s.GetRotation();
	temp.rotation_depth.y = s.GetDepth();
	return temp;
}