#pragma once

#include "BaseLight.h"


class DirectionalLight : public BaseLight
{
private:
	glm::vec3 direction = glm::vec3(1.f);
	glm::mat4 FrustrumProjection = glm::ortho(-10.0f, 10.0f, -10.0f, 10.0f, 1.f, 20.5f);
	glm::vec3 FrustrumPosition = glm::vec3(7.f, 8.f, 1.f);
	glm::mat4 View = glm::mat4(1.f);
	glm::mat4 LightSpaceMatrix = glm::mat4(1.f);
	

public:
	DirectionalLight(int index, eLightType type);
	void SetDirection(glm::vec3& dir);
	void SetAmbient(glm::vec3& ambient);
	void SetDiffuse(glm::vec3& diff);
	void SetSpecular(glm::vec3& spec);
	void SetFrustrumPosition(glm::vec3 newPos);
	glm::vec3& GetFrustrumPosition();
	glm::vec3& GetDirection() override;
	glm::mat4& GetLightSpaceMatrix();
	glm::mat4& GetFrustrumProjection();
	glm::mat4& GetView();
	void SetCastShadows(bool castShadows) { this->castShadows = castShadows; };
	bool& GetCastShadows() { return this->castShadows; };

	void SetUniforms(Shader& shader) override;
	eLightType GetLightType() override;
};