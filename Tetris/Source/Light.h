#pragma once

class Light
{
public:
	GW::MATH::GVECTORF LightColor{ 1, 1, 1, 1 };
	GW::MATH::GVECTORF LightAmbient{ 0, 0, 0, 0 };
	float LightIntensity = 1;
	bool CastShadow = false;
};

