#include "UIRenderer.h"


bool ESG::UIRenderer::Init(std::shared_ptr<flecs::world> _game,
	std::weak_ptr<const GameConfig> _gameConfig,
	GW::GRAPHICS::GDirectX11Surface _d3d,
	GW::SYSTEM::GWindow _window,
	LevelLogic* _levelLogic
)	
{
	// save a handle to the ECS & game settings
	game = _game;
	levelLogic = _levelLogic;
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

		D3D11_SUBRESOURCE_DATA bData1 = { &alphaData, 0, 0 };
		CD3D11_BUFFER_DESC bDesc1(sizeof(alphaData), D3D11_BIND_CONSTANT_BUFFER, D3D11_USAGE_DYNAMIC, D3D11_CPU_ACCESS_WRITE);
		hr = creator->CreateBuffer(&bDesc1, &bData1, alphaBuffer.GetAddressOf());
	}

	{
		// store the current width and height of the client's window
		win.GetClientWidth(screenWidth);
		win.GetClientHeight(screenHeight);
		
	}

	{
		CD3D11_BUFFER_DESC svbDesc(sizeof(TextVertex) * 6 * 5000, D3D11_BIND_VERTEX_BUFFER, D3D11_USAGE_DYNAMIC, D3D11_CPU_ACCESS_WRITE);
		hr = creator->CreateBuffer(&svbDesc, nullptr, vertexBufferText.GetAddressOf());

		//CD3D11_BUFFER_DESC dvbDesc(sizeof(TextVertex) * 6 * 5000, D3D11_BIND_VERTEX_BUFFER, D3D11_USAGE_DYNAMIC, D3D11_CPU_ACCESS_WRITE);
		//hr = creator->CreateBuffer(&dvbDesc, nullptr, vertexBufferDynamicText.GetAddressOf());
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
				HUDS.clear();
			});
	updateDraw = game->system<HUD>().kind(flecs::OnUpdate)
		.each([this](flecs::entity e, HUD& hud)
			{
				if (e.has<Show>())
				{
					HUDS.push_back(hud);
				}
				
			});
	completeDraw = game->system<UISystem>().kind(flecs::PostFrame)
		.each([this](flecs::entity e, UISystem& s)
			{
				if (Rendering)
				{
					ID3D11Device* creator = nullptr;
					d3d.GetDevice((void**)&creator);
					Update();
					// grab the context & render target
					ID3D11DeviceContext* con;
					ID3D11RenderTargetView* view;
					ID3D11DepthStencilView* depth;
					IDXGISwapChain* swap;

					d3d.GetImmediateContext((void**)&con);
					d3d.GetRenderTargetView((void**)&view);
					d3d.GetDepthStencilView((void**)&depth);
					d3d.GetSwapchain((void**)&swap);

					//const void* address = static_cast<const void*>(view);
					//std::stringstream ss;
					//ss << address;
					//std::string addressValue = ss.str();
					//if (std::strcmp("CCCCCCCCCCCCCCCC", addressValue.c_str()) == 0)
					//{
					//	con->Release();
					//	depth->Release();
					//	return;
					//}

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

					con->IASetIndexBuffer(indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);
					con->VSSetShader(vertexShader.Get(), nullptr, 0);
					con->PSSetShader(pixelShader.Get(), nullptr, 0);
					con->IASetInputLayout(vertexFormat.Get());
					// set the topology
					con->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
					// set and update the constant buffer (cb)
					con->VSSetConstantBuffers(0, 1, constantBuffer.GetAddressOf());
					con->PSSetConstantBuffers(0, 1, alphaBuffer.GetAddressOf());

					float ratio = 0;
					d3d.GetAspectRatio(ratio);
					// loop through all of the hud items and draw each one
					for (size_t i = 0; i < HUDS.size(); i++)
					{
						/*if (!HUDS[i].show)
						{
							continue;
						}*/
						ID3D11Buffer* const buffs[] = { vertexBuffer.Get() };
						con->IASetVertexBuffers(0, ARRAYSIZE(buffs), buffs, strides, offsets);
						for (auto sprite : HUDS[i].sprites)
						{
							Sprite current = sprite.second;
							if (current.GetTextureIndex().length() == 0)
							{
								continue;
							}
							constantBufferData = UpdateSpriteConstantBufferData(current);
							// set the sprite's scissor rect
							auto scissor = current.GetScissorRect();
							D3D11_RECT rect = { (LONG)scissor.min.x, (LONG)scissor.min.y, (LONG)scissor.max.x, (LONG)scissor.max.y };
							con->RSSetScissorRects(1, &rect);
							// update the constant buffer with the current sprite's data
							con->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &constantBufferData, 0, 0);

							GW::MATH::GVECTORF alpha{ sprite.second.GetAlpha(), 0, 0, 0 };
							D3D11_MAPPED_SUBRESOURCE subresource = { 0 };
							con->Map(alphaBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &subresource);
							memcpy(subresource.pData, &alpha, sizeof(alpha));
							con->Unmap(alphaBuffer.Get(), 0);

							// set a texture (srv) and sampler to the pixel shader
							con->PSSetShaderResources(0, 1, GetShaderResource(current.GetTextureIndex()));
							con->PSSetSamplers(0, 1, samplerState.GetAddressOf());
							// now we can draw
							con->DrawIndexed(6, 0, 0);
						}

						con->IASetVertexBuffers(0, 1, vertexBufferText.GetAddressOf(), strides, offsets);
						con->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
						for (auto text : HUDS[i].staticTexts)
						{
							D3D11_MAPPED_SUBRESOURCE subresource = { 0 };
							con->Map(vertexBufferText.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &subresource);
							memcpy(subresource.pData, text.second.GetVertices().data(), sizeof(TextVertex) * text.second.GetVertices().size());
							con->Unmap(vertexBufferText.Get(), 0);

							GW::MATH::GVECTORF alpha{ text.second.GetAlpha(), 0, 0, 0 };
							con->Map(alphaBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &subresource);
							memcpy(subresource.pData, &alpha, sizeof(alpha));
							con->Unmap(alphaBuffer.Get(), 0);

							// update the constant buffer data for the text
							constantBufferData = UpdateTextConstantBufferData(text.second);
							// bind the texture used for rendering the font
							con->PSSetShaderResources(0, 1, GetShaderResource("font_consolas_32"));
							// update the constant buffer with the text's data
							con->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &constantBufferData, 0, 0);
							// draw the static text using the number of vertices
							con->Draw(text.second.GetVertices().size(), 0);
						}

						for (auto text : HUDS[i].dynamicTexts)
						{
							text.second.Update(viewPortWidth * (800.0f / viewPortWidth), viewPortHeight * (450.0f / viewPortHeight));

							D3D11_MAPPED_SUBRESOURCE subresource = { 0 };
							con->Map(vertexBufferText.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &subresource);
							memcpy(subresource.pData, text.second.GetVertices().data(), sizeof(TextVertex) * text.second.GetVertices().size());
							con->Unmap(vertexBufferText.Get(), 0);

							GW::MATH::GVECTORF alpha{ text.second.GetAlpha(), 0, 0, 0 };
							con->Map(alphaBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &subresource);
							memcpy(subresource.pData, &alpha, sizeof(alpha));
							con->Unmap(alphaBuffer.Get(), 0);

							float width = 0;
							float height = 0;

							if (screenWidth * 0.5625f <= screenHeight)
							{
								width = screenWidth;
								height = screenWidth * 0.5625f;
							}
							else
							{
								height = screenHeight;
								width = screenHeight * 1.778f;

							}

							// update the constant buffer data for the text
							constantBufferData = UpdateTextConstantBufferData(text.second);
							// bind the texture used for rendering the font
							con->PSSetShaderResources(0, 1, GetShaderResource("font_consolas_32"));
							// update the constant buffer with the text's data
							con->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &constantBufferData, 0, 0);
							// draw the static text using the number of vertices
							con->Draw(text.second.GetVertices().size(), 0);
						}
					}

					swap->Present(1, 0);
					swap->Release();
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

	if (screenWidth * 0.5625f <= screenHeight)
	{
		viewPortWidth = screenWidth;
		viewPortHeight = screenWidth * 0.5625f;
		viewport.TopLeftX = 0;
		viewport.TopLeftY = (screenHeight - viewPortHeight) / 2;
	}
	else
	{
		viewPortHeight = screenHeight;
		viewPortWidth = screenHeight * 1.778f;
		viewport.TopLeftX = (screenWidth - viewPortWidth) / 2;
		viewport.TopLeftY = 0;
	}

	viewport.Height = viewPortHeight;
	viewport.Width = viewPortWidth;

	//Update all sprite scissor size
	for (int i = 0; i < HUDS.size(); i++)
	{
		for (auto sprite : HUDS[i].sprites)
		{
			auto scissor_rect = sprite.second.GetScissorRect();
			scissor_rect.max.x = viewport.TopLeftX + viewPortWidth;
			scissor_rect.max.y = viewport.TopLeftY + viewPortHeight;
			scissor_rect.min.x = 0;
			scissor_rect.min.y = 0;
			HUDS[i].sprites[sprite.second.GetName()].SetScissorRect(scissor_rect);
		}
		
	}


	//float tempScore = std::stof(scoreTextDynamic.GetText());
	//float tempScore = 0;
	//tempScore = levelLogic->GetBoard()->score.value;

	// update the viewport for the render target
	//viewport = { 0.0f, 0.0f, (float)screenWidth, (float)screenHeight, 0.0f, 1.0f };
	con->RSSetViewports(1, &viewport);
	// store the total elapsed time
	//static auto start = std::chrono::steady_clock::now();
	//double elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();

	// store the state of each key in an array of key states
	//float states[256] = { 0 };
	//for (size_t i = 0; i < ARRAYSIZE(states); i++)
	//{
	//	// poll each key to see their states
	//	inputProxy.GetState(G_KEY_UNKNOWN + i, states[i]);
	//}
	
	//scoreTextDynamic.SetText(std::to_string((int)round(tempScore)));
	//// update the dynamic text so we create the vertices
	//scoreTextDynamic.Update(width * (800.0f / width), height * (450.0f / height));
	//// upload the new information to the vertex buffer using map / unmap
	//const auto& verts = scoreTextDynamic.GetVertices();
	//D3D11_MAPPED_SUBRESOURCE msr = { 0 };
	//con->Map(vertexBufferDynamicText.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);
	//memcpy(msr.pData, verts.data(), sizeof(TextVertex) * verts.size());
	//con->Unmap(vertexBufferDynamicText.Get(), 0);

	con->Release();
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

ID3D11ShaderResourceView** ESG::UIRenderer::GetShaderResource(std::string spriteName)
{
	auto temp = shaderResourceView.find(spriteName);
	if (temp == shaderResourceView.end())
	{
		std::wstring texturePath = LTEXTURES_PATH;

		std::string tempName = spriteName + ".dds";
		int size_needed = MultiByteToWideChar(CP_UTF8, 0, &tempName[0], (int)tempName.size(), NULL, 0);
		std::wstring wstrTo(size_needed, 0);
		MultiByteToWideChar(CP_UTF8, 0, &tempName[0], (int)tempName.size(), &wstrTo[0], size_needed);

		texturePath += wstrTo;

		HRESULT hr = E_NOTIMPL;
		ID3D11Device* creator;
		d3d.GetDevice((void**)&creator);
		Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> tempView;
		hr = DirectX::CreateDDSTextureFromFile(creator, texturePath.c_str(), nullptr, tempView.GetAddressOf());
		shaderResourceView[spriteName] = tempView;
		return shaderResourceView[spriteName].GetAddressOf();
	}
	else
	{
		return shaderResourceView[spriteName].GetAddressOf();
	}
}