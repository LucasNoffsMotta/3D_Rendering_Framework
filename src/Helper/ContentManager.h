#ifndef  CONTENT_MANAGER_CLASS_H
#define CONTENT_MANAGER_CLASS_H


#include "../Renderer/Shader.h"
#include <map>
#include "../Renderer/Camera.h"
#include "../Renderer/Texture.h"
#include "../Renderer/Model.h"
#include "InputManager.h"
#include "../Renderer/BaseLight.h"
#include "../Renderer/PointLight.h"
#include "../Renderer/SpotLight.h"
#include "../Renderer/DirectionalLight.h"
#include "glm/glm.hpp"
#include "../Renderer/Entity.h"
#include "eRenderMode.h"
#include "ePostProcessEffect.h"
#include "../Renderer/Renderer.h"
#include <unordered_map>



static class ContentManager
{
public:
	static std::unordered_map<eRenderMode, Shader*>  Shaders;
	static std::unordered_map<std::string, glm::vec3> Colors;
	static std::unordered_map<std::string, Camera*> Cameras;
	static std::unordered_map<std::string, Texture*> Textures;
	static std::unordered_map<std::string, std::unique_ptr<DirectionalLight>> DirectionalLights;
	static std::unordered_map<std::string, PointLight*> PointLights;
	static std::unordered_map<std::string, std::unique_ptr<SpotLight>> SpotLights;
	static std::unordered_map<std::string, Model*> Models;
	static std::unordered_map<eHierarchyLevel, std::vector<Entity*>> Entities;
	static std::unordered_map<int, Entity*> EntitiesByID;
	static std::unordered_map<std::string, InputManager*> Controllers;
	static eRenderMode GlobalRenderMode;
	static ePostProcessEffect GlobalPostProcessMode;
	static Renderer* GlobalRenderer;
	static glm::mat4 LightSpaceMatrix;
	static bool newEntityAdded;




	static GLFWwindow* mainWindow;
	static const int SCR_WIDTH = 1800;
	static const int SCR_HEIGHT = 1800;

	static const int SHADOWMAP_RESOLUTION = 2048;

	static int GLOBAL_ENTITY_ID_COUNTER;
	

	static int FRAMEBUFFER_SCREEN_SIZE_X;
	static int FRAMEBUFFER_SCREEN_SIZE_Y;

	static const int MAX_POINT_LIGHTS = 10;
	static const int MAX_SPOT_LIGHTS = 10;

	static void SetMouseInputMode(bool isEnabled);
	static bool IsMouseEnabled;

	static Shader* LoadShader(const char* vertexSource, const char* fragmentSource, eRenderMode renderMode, const char* geometrySource = nullptr);
	static Texture* LoadTexture(const char* texturePath, std::string name);
	static Model* LoadModel(std::string path, std::string name);

	static glm::vec3 GetColor(std::string color);
	static void InsertColor(std::string name, glm::vec3 rgb);
	static Shader* GetShader(eRenderMode shader);
	static void InitColors();
	static Entity* CreateEntity(eHierarchyLevel level, Model* model, glm::vec3 pos, glm::vec3 scale, float rotation, bool outline, bool isTranslucid);
	static void AddCamera(Camera* cam, std::string name);
	static PointLight* AddPointLight(int index);
	static void AddSpotLight(int index);
	static void AddDirectionalLight(int index);
	static void AddController(std::string name);
	static void SetMainWindow(GLFWwindow* window);
	static void SetGlobalRenderMode(eRenderMode mode);
	static void SetPostProcessEffect(ePostProcessEffect effect);
	static void GetGlobalRenderMode(InputManager* controller);
	static Entity* GetEntityByID(int id);
};



#endif // ! CONTENT_MANAGER_CLASS_H
