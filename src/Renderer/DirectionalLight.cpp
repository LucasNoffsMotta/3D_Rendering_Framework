#include "DirectionalLight.h"
#include "Entity.h"

DirectionalLight::DirectionalLight(int index, eLightType type)
{
	color = glm::vec3(0.001f, 0.001f, 0.05f);
	this->lightIndex = index;
	this->type = type;
}

void DirectionalLight::SetDirection(glm::vec3& dir)
{
	this->direction = dir;
}

void DirectionalLight::SetAmbient(glm::vec3& ambient)
{
	this->ambient = ambient;
}

void DirectionalLight::SetDiffuse(glm::vec3& diff)
{
	this->diffuse = diff;
}

void DirectionalLight::SetSpecular(glm::vec3& spec)
{
	this->specular = spec;
}

void DirectionalLight::SetFrustrumPosition(glm::vec3 newPos)
{
	FrustrumPosition = newPos;
}

glm::vec3& DirectionalLight::GetFrustrumPosition()
{
	return FrustrumPosition;
}

glm::vec3& DirectionalLight::GetDirection()
{
	return direction;
}

glm::mat4& DirectionalLight::GetLightSpaceMatrix()
{
	LightSpaceMatrix = glm::mat4(1.f);
	LightSpaceMatrix = FrustrumProjection * GetView();
	return LightSpaceMatrix;
}

glm::mat4& DirectionalLight::GetFrustrumProjection()
{
	return this->FrustrumProjection;
}

glm::mat4& DirectionalLight::GetView()
{
	View = glm::lookAt(
		FrustrumPosition,
		direction,
		glm::vec3(0, 1, 0)
	);

	return View;
}


eLightType DirectionalLight::GetLightType()
{
	return this->type;
}

void DirectionalLight::SetUniforms(Shader& shader) 
{
	std::string prefix = BaseLight::SetBaseUniforms(shader);
	shader.SetUniform3fv((prefix + "direction").c_str(), this->direction);
}
