#pragma once
#include <map>
#include "SceneNode.h"
#include "Renderer.h"
#include "Entity.h"
#include "../Helper/eRenderMode.h"


struct HierarchyLevel
{
	eHierarchyLevel level;

	HierarchyLevel(eHierarchyLevel _level)
	{
		level = _level;
	}
};

class SceneManager
{
private:
	std::map<eRenderMode, Shader*> RootShaderMap;
	std::vector<Entity*> Entities;
	std::vector<HierarchyLevel> hierarchy;
	SceneNode* RootNode;
	Window* window;

	glm::vec3 sceneOrigin = glm::vec3(0.f);
	glm::vec3 baseScale = glm::vec3(1);
	glm::mat4 Projection;
	glm::mat4 LightMapProjection;
	std::vector<BaseLight*> GlobalLights;
	
	//FBO Test
	Entity* FboTestCube;

	//REFLECTION TEST
	Entity* DynamicReflectiveObject;

	void InitFramebuffer();
	void SetGlobalLightUniforms(Shader& shader);
	void LoadShaderSingletons();
	void LoadModelsAndSetPositions();
	void LoadGlobalLigths();
	void LoadCamera();
	void FillSceneTree(SceneNode* node);
	void LoadProjectionMatrix();
	void InitHierarchyStructs();
	void LoadEmptyTreeBasedOnLevels();
	void AddNode(SceneNode* node, int level);
	void RenderSceneOnEnviromentMap(glm::vec3 modelOrigin);


	//Render scene steps
	void DrawShadowMap();
	void UpdateSceneComponents();
	void DrawToFramebuffer();
	void DrawToEnviromentMap();
	void DrawScene();
	void DrawRotatingModel();
	void DrawPostProcessTexture();

	void UpdateShadowMapView();



public:
	void InitScene(Window& window);	
	void RenderScene();
};