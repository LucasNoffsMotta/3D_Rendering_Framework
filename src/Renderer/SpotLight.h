#pragma once

#include "BaseLight.h"

class SpotLight : public BaseLight
{
private:

	float constant = 1.f;
	float linear = 0.09f;
	float quadratic = 0.032f;
	float innerCutOff = glm::cos(glm::radians(15.5f));
	float outerCutoff = glm::cos(glm::radians(35.0f));
	glm::vec3 direction = glm::vec3(1);

public:
	SpotLight();
	SpotLight(int index, eLightType type);
	void SetUniforms(Shader& shader) override;
	eLightType GetLightType() override;
	void SetDirection(glm::vec3 dir) override;
};

