#pragma once

#include "BaseLight.h"
#include <glm/glm.hpp>


class PointLight : public BaseLight
{
private:
	float constant = 1.f;
	float linear = 0.09f;
	float quadratic = 0.032f;

public:

	float& GetConstant();
	float& GetLinear();
	float& GetQuadratic();

	PointLight(int index, eLightType type);
	void SetUniforms(Shader& shader) override;
	eLightType GetLightType() override;
};