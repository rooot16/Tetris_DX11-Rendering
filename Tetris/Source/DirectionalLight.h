#pragma once
#include "Light.h"

class DirectionalLight : public Light
{
public:
	GW::MATH::GVECTORF LightDirection = { -1, -1, 0 };
	GW::MATH::GMATRIXF ViewMatrix = GW::MATH::GIdentityMatrixF;
	GW::MATH::GMATRIXF ProjectionMatrix = GW::MATH::GIdentityMatrixF;

	DirectionalLight(GW::MATH::GVECTORF color, GW::MATH::GVECTORF direction, GW::MATH::GVECTORF ambient = { 0,0,0,0 }, float intensity = 1.0f, bool castShadow = false)
	{
		LightColor = color;
		LightDirection = direction;
		LightAmbient = ambient;
		LightIntensity = intensity;
		CastShadow = castShadow;
		GW::MATH::GVector::ScaleF(LightColor, LightIntensity, LightColor);
	}

	DirectionalLight()
	{

	}

	void NormalizeDirection()
	{
		GW::MATH::GVector::NormalizeF(LightDirection, LightDirection);
	}

	void BuildMatrix(float zNear, float zFar, float width, float height, float sceneHeight)
	{
		ProjectionMatrix.row1 = { 2.0f / width, 0, 0, 0 };
		ProjectionMatrix.row2 = { 0, 2.0f / height, 0, 0 };
		ProjectionMatrix.row3 = { 0, 0, 1.0f / (zFar - zNear), 0 };
		ProjectionMatrix.row4 = { 0, 0, zNear / (zNear - zFar), 1 };

		GW::MATH::GMatrix::LookAtLHF
		(
			GW::MATH::GVECTORF{ -2 * sceneHeight * LightDirection.x, -2 * sceneHeight * LightDirection.y, -2 * sceneHeight * LightDirection.z }, 
			GW::MATH::GVECTORF{ 0.0f, 0.0f, 0.0f },
			GW::MATH::GVECTORF{ 0.0f, 1.0f, 0.0f }, ViewMatrix
		);
	}
};
