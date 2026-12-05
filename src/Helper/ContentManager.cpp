#include "ContentManager.h"
#include "../Renderer/Shader.h"



std::unordered_map<eRenderMode, Shader*>                                    ContentManager::Shaders;
std::unordered_map<std::string, glm::vec3>                                  ContentManager::Colors;
std::unordered_map<std::string, Camera*>                                    ContentManager::Cameras;
std::unordered_map<std::string, Texture*>                                   ContentManager::Textures;
std::unordered_map<std::string, PointLight*>                                ContentManager::PointLights;
std::unordered_map<std::string, std::unique_ptr<SpotLight>>                 ContentManager::SpotLights;
std::unordered_map<std::string, std::unique_ptr<DirectionalLight>>          ContentManager::DirectionalLights;
std::unordered_map<std::string, Model*>                                     ContentManager::Models;
std::unordered_map<std::string, InputManager*>                              ContentManager::Controllers;
GLFWwindow*                                                                 ContentManager::mainWindow;
std::unordered_map<eHierarchyLevel, std::vector<Entity*>>                   ContentManager::Entities;
std::unordered_map<int, Entity*>                                            ContentManager::EntitiesByID;
Renderer*                                                                   ContentManager::GlobalRenderer;

int                                                             ContentManager::FRAMEBUFFER_SCREEN_SIZE_X = 0;
int                                                             ContentManager::FRAMEBUFFER_SCREEN_SIZE_Y = 0;
eRenderMode                                                     ContentManager::GlobalRenderMode;
ePostProcessEffect                                              ContentManager::GlobalPostProcessMode;
bool                                                            ContentManager::newEntityAdded = false;
bool                                                            ContentManager::IsMouseEnabled = false;
int                                                             ContentManager::GLOBAL_ENTITY_ID_COUNTER = 0;
glm::mat4                                                       ContentManager::LightSpaceMatrix = glm::mat4(1.f);



void ContentManager::SetMouseInputMode(bool isEnabled)
{
    if (isEnabled)     glfwSetInputMode(ContentManager::mainWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    else               glfwSetInputMode(ContentManager::mainWindow, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);
}

Shader* ContentManager::LoadShader(const char* vertexSource, const char* fragmentSource, eRenderMode renderMode, const char* geometrySource)
{
    Shaders[renderMode] = new Shader(vertexSource, fragmentSource, geometrySource);
    return Shaders[renderMode];
}

Texture* ContentManager::LoadTexture(const char* texturePath, std::string name)
{
    Textures[name] = new Texture(texturePath);
    return Textures[name];
}

Model* ContentManager::LoadModel(std::string modelpath, std::string name)
{
    std::string fullPath = "res/models" + modelpath;
    Models[name] = new Model(fullPath.c_str());
    return Models[name];
}

glm::vec3 ContentManager::GetColor(std::string color)
{
    return Colors[color];
}

void ContentManager::InsertColor(std::string name, glm::vec3 rgb)
{
    glm::vec3 normalizedColor = glm::vec3(rgb.x / 255.f, rgb.y / 255.f, rgb.z / 255.f);
    Colors[name] = normalizedColor;
}

Shader* ContentManager::GetShader(eRenderMode rendeMode)
{
    return Shaders[rendeMode];
}

void ContentManager::InitColors()
{
    glm::vec3 red = glm::vec3(255.f, 0.f, 0.f);
    glm::vec3 blue = glm::vec3(0.f, 0.f, 0.f);
    glm::vec3 green = glm::vec3(0.f, 255.f, 0.f);
    glm::vec3 yellow = glm::vec3(0.f, 255.f, 255.f);
    glm::vec3 brown = glm::vec3(150.f, 75.f, 0.f);
    glm::vec3 white = glm::vec3(255.f, 255.f, 255.f);
    InsertColor("red", red);
    InsertColor("blue", blue);
    InsertColor("green", green);
    InsertColor("yellow", yellow);
    InsertColor("brown", brown);
    InsertColor("white", white);
}

Entity* ContentManager::CreateEntity(eHierarchyLevel level, Model* model, glm::vec3 pos, glm::vec3 scale, float rotation, bool outline, bool isTranslucid)
{
    Entity* e = new Entity(model, level);
    e->SetWorldPosition(pos);
    e->SetScale(scale);
    e->Rotate(rotation);
    e->SetOutline(outline);
    
    e->SetIsTranslucid(isTranslucid);
    e->SetID(GLOBAL_ENTITY_ID_COUNTER);
    EntitiesByID[GLOBAL_ENTITY_ID_COUNTER] = e;
    GLOBAL_ENTITY_ID_COUNTER++;
    Entities[level].push_back(e);
    return e;
}


void ContentManager::AddCamera(Camera* cam, std::string name)
{
    ContentManager::Cameras[name] = cam;
}

PointLight* ContentManager::AddPointLight(int index)
{
    ContentManager::PointLights[std::to_string(index)] = new PointLight(index, eLightType::Point);
    return  ContentManager::PointLights[std::to_string(index)];
}

void ContentManager::AddSpotLight(int index)
{
    ContentManager::SpotLights[std::to_string(index)] = std::make_unique<SpotLight>(index, eLightType::Spot);
}

void ContentManager::AddDirectionalLight(int index)
{
    ContentManager::DirectionalLights[std::to_string(index)] = std::make_unique<DirectionalLight>(index, eLightType::Directional);
}

void ContentManager::AddController(std::string name)
{
    ContentManager::Controllers[name] = new InputManager();
}

void ContentManager::SetMainWindow(GLFWwindow* window)
{
    ContentManager::mainWindow = window;
}

void ContentManager::SetGlobalRenderMode(eRenderMode mode)
{
    ContentManager::GlobalRenderMode = mode;
}

void ContentManager::SetPostProcessEffect(ePostProcessEffect effect)
{
    ContentManager::GlobalPostProcessMode = effect;
}

void ContentManager::GetGlobalRenderMode(InputManager* controller)
{
    if (controller->Inputs[eInput::RenderMode_Debug])
    {
        ContentManager::GlobalRenderMode = eRenderMode::DebugMode;
    }

    if (controller->Inputs[eInput::RenderMode_DepthTest])
    {
        ContentManager::GlobalRenderMode = eRenderMode::DepthTestMode;
    }

    if (controller->Inputs[eInput::RenderMode_LightsOff])
    {
        ContentManager::GlobalRenderMode = eRenderMode::NoLights;
    }

    if (controller->Inputs[eInput::RenderMode_LitAndReflection])
    {
        ContentManager::GlobalRenderMode = eRenderMode::FullRender;
    }
}

Entity* ContentManager::GetEntityByID(int id)
{
    return ContentManager::EntitiesByID[id];
}

