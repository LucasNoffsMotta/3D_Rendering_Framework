#include "SceneManager.h"
#include "../Helper/ContentManager.h"




void SceneManager::LoadShaderSingletons()
{
    RootShaderMap[eRenderMode::RenderNormals_GeometryShader] = ContentManager::LoadShader(
        "src/Shader/3DVertex.glsl",
        "src/Shader/RenderNormals_Frag.glsl",
        eRenderMode::RenderNormals_GeometryShader,
        "src/Shader/GeometryShader.glsl"
    );

    RootShaderMap[eRenderMode::FullRender] = ContentManager::LoadShader(
        "src/Shader/3DVertex.glsl",
        "src/Shader/FullRenderFragment.glsl",
        eRenderMode::FullRender
    );

    RootShaderMap[eRenderMode::FullRender_Instanced] = ContentManager::LoadShader(
        "src/Shader/3DVertex_Instancing.glsl",
        "src/Shader/FullRenderFragment.glsl",
        eRenderMode::FullRender_Instanced
    );

    RootShaderMap[eRenderMode::Outline] = ContentManager::LoadShader(
        "src/Shader/3DVertex.glsl",
        "src/Shader/OutLineColor.glsl",
        eRenderMode::Outline
    );

    RootShaderMap[eRenderMode::PostProcessing] = ContentManager::LoadShader(
        "src/Shader/PostProcessVertex.glsl",
        "src/Shader/PostProcessFragment.glsl",
        eRenderMode::PostProcessing);
    

    RootShaderMap[eRenderMode::PostProcessingOnModel] = ContentManager::LoadShader(
        "src/Shader/3DVertex.glsl",
        "src/Shader/PostProcessFragment.glsl",
        eRenderMode::PostProcessingOnModel);


    RootShaderMap[eRenderMode::SkyBox] = ContentManager::LoadShader(
        "src/Shader/SkyBoxVertex.glsl",
        "src/Shader/SkyBoxFragment.glsl",
        eRenderMode::SkyBox);

    RootShaderMap[eRenderMode::ModelDisplay] = ContentManager::LoadShader(
        "src/Shader/3DVertex_DisplayRotatingModel.glsl",
        "src/Shader/3DFragment_Texture.glsl",
        eRenderMode::ModelDisplay);

    RootShaderMap[eRenderMode::ShadowMap_Debug] = ContentManager::LoadShader(
        "src/Shader/ShadowMapVertex.glsl",
        "src/Shader/ShadowMapFragment.glsl",
        eRenderMode::ShadowMap_Debug);
}

void SceneManager::LoadModelsAndSetPositions()
{
    /*
    *  MODELS
    */

    int objID = 0;
    Model* carModel = ContentManager::LoadModel("/Car/evo_blendswap.obj", "car");
    Model* cube = ContentManager::LoadModel("/Cube/PinkCube.obj", "cube");
    Model* otherCube = ContentManager::LoadModel("/Cube/PinkCube.obj", "cube");
    Model* pumpkin = ContentManager::LoadModel("/Pumpkin/HalloweenPumpkin.obj", "pumpkin");
    Model* spiderMan = ContentManager::LoadModel("/spiderman/Spiderman.obj", "spider");
    Model* tree = ContentManager::LoadModel("/LowPolyTree/LowPolyTree.obj", "tree");

    /*
    *  TEXTURED FLOOR:
    */

    Texture grassFloor = Texture("res/textures/woodenFloor.jpg", true);
    grassFloor.SetTextureType(eTextureType::Diffuse);
    Model* floor = new Model();
    floor->Load2DQuadTextureMesh(grassFloor, 200, 500);
    Texture specularFloor = grassFloor;
    specularFloor.SetTextureType(eTextureType::Specular);
    floor->PushNewTexture(specularFloor);
    floor->PushNewTexture(*ContentManager::GlobalRenderer->GetShadowMapTexture());
    carModel->PushNewTexture(*ContentManager::GlobalRenderer->GetShadowMapTexture());

    /*
    *  END OF TEXTURED FLOOR!
    */

    Model* transparentWindow = new Model();
    Model* frameBufferTestModel = new Model();
    Model* skyBoxCube = new Model();

    Model* testCube = new Model();
    Texture t = Texture("res/textures/grass_floor.jpg"); 
    testCube->Load3DCube(t);

    Texture sky = Texture();
    sky.CreateCubemapTexture("res/textures/skybox");
    sky.SetTextureType(eTextureType::Diffuse_CubeMap);

    Texture momoFace = Texture();
    momoFace.CreateCubemapTexture("res/textures/momoSkyBox");
    momoFace.SetTextureType(eTextureType::Diffuse_CubeMap);
    skyBoxCube->Load3DCubeMap(sky);

    /*
    *   REFLECTIVE OBJ:
    */

    //Pushing the skybox texture to create reflection effect (used as a texture on those models, shader use this texture to sample values from)
    //Test: Enviroment map texture 
    //Obs: To render a framebuffer texture to a model, just Push new texture calling GetFramebufferTexture and make sure that the fbo is receiving data on the render pass
    //cube->PushNewTexture(*ContentManager::GlobalRenderer->GetEnviromentMapTexture());

    //DynamicReflectiveObject = ContentManager::CreateEntity(NO_STENCIL_TEST, cube, glm::vec3(-10, 2, 1), glm::vec3(1), 0, false, false);

    /*
    *   END OF REFLECTIVE OBJ
    */

    
    pumpkin->PushNewTexture(momoFace);
    spiderMan->PushNewTexture(momoFace);

    Model* pointLightModel = new Model(); 
    pointLightModel->Load2DQuadTextureMesh("D:/Projetos/c++/OpenGL/Assets/Textures/PointLight.png", 1);
    transparentWindow->Load2DQuadTextureMesh("res/textures/blending_transparent_window.png", 1);

    Model* grassModel = new Model();
    grassModel->Load2DQuadTextureMesh("res/textures/grass.png", 1);

    grassModel->SetUseInstanced(100000, 0.5);
    tree->SetUseInstanced(1000, 4);
    tree->PushNewTexture(*ContentManager::GlobalRenderer->GetShadowMapTexture());

    /*
    *  ENTITIES
    */


    DynamicReflectiveObject = ContentManager::CreateEntity(NO_STENCIL_TEST, testCube, glm::vec3(7, 2.0, 1), glm::vec3(1), 0, false, false);
    ContentManager::CreateEntity(NO_STENCIL_TEST, floor, sceneOrigin, glm::vec3(1000), 90, false, false);
    ContentManager::CreateEntity(NO_STENCIL_TEST, carModel, glm::vec3(7, 2.0, 1), glm::vec3(1), 0, false, false);
    //ContentManager::CreateEntity(NO_STENCIL_TEST, tree, glm::vec3(14, 1.0, 1), glm::vec3(1), 270, false, false);

   // ContentManager::CreateEntity(TRANSLUCID, transparentWindow, glm::vec3(10, 2, 1), glm::vec3(1), 0, false, true);
  //  ContentManager::CreateEntity(TRANSLUCID, transparentWindow, glm::vec3(13, 2, 1), glm::vec3(1), 0, false, true);
   // ContentManager::CreateEntity(TRANSLUCID, transparentWindow, glm::vec3(15, 2, 1), glm::vec3(1), 0, false, true);

 //   ContentManager::CreateEntity(NO_STENCIL_TEST, spiderMan, glm::vec3(12, 2, 1), glm::vec3(1), 90, false, true);
 //   ContentManager::CreateEntity(NO_STENCIL_TEST, grassModel, glm::vec3(1, 0.5, 1), glm::vec3(1), 90, false, true);
 //   ContentManager::CreateEntity(NO_STENCIL_TEST, pumpkin, glm::vec3(0, 6.5, 0), glm::vec3(1), 0, false, false);
 //   ContentManager::CreateEntity(NO_STENCIL_TEST, otherCube, glm::vec3(0, 2.5, 0), glm::vec3(1), 0, false, false);
    ContentManager::CreateEntity(SKY_BOX, skyBoxCube, sceneOrigin, glm::vec3(1), 0, false, false);


    //Display normals:  Acivate the property show normals on entity


    for (int i = 0; i < GlobalLights.size(); i++)
    {
        if (GlobalLights[i]->GetLightType() == eLightType::Point)
        {
            ContentManager::CreateEntity(NO_STENCIL_TEST, pointLightModel, GlobalLights[i]->GetWorldPosition(), glm::vec3(0.4), 90, false, false);
        }
    }

}

void SceneManager::LoadGlobalLigths()
{
    glm::vec3 pointPos = glm::vec3(0, 7, 0);
    glm::vec3 pointColor = glm::vec3(0.01, 0.01, 0.4784);

    //POINT
    for (int i = 0; i < ContentManager::MAX_POINT_LIGHTS; i++)
    {
        PointLight* l = ContentManager::AddPointLight(i);
        l->SetColor(pointColor);
        l->SetPosition(pointPos);
        pointPos.x +=20;
        GlobalLights.push_back(l);
    }

    //DIR
    glm::vec3 directionalDir = glm::vec3(-0.2f, -1.0f, -0.3f);
    glm::vec3 ambient = glm::vec3(0.1f);
    glm::vec3 diff = glm::vec3(1.0f);
    glm::vec3 spec = glm::vec3(0.0f);

    for (int i = 0; i < 1; i++)
    {
        ContentManager::AddDirectionalLight(i);
        ContentManager::DirectionalLights[std::to_string(i)]->SetDirection(directionalDir);
        ContentManager::DirectionalLights[std::to_string(i)]->SetSpecular(spec);
        ContentManager::DirectionalLights[std::to_string(i)]->SetDiffuse(diff);
        ContentManager::DirectionalLights[std::to_string(i)]->SetAmbient(ambient);
        GlobalLights.push_back(ContentManager::DirectionalLights[std::to_string(i)].get());
    }

    //SPOT
    glm::vec3 spotPos = ContentManager::Cameras["main"]->CameraPos; 
    glm::vec3 direction = ContentManager::Cameras["main"]->CameraFront;
    glm::vec3 spotColor = glm::vec3(1, 1, 0.1);

    for (int i = 0; i < ContentManager::MAX_SPOT_LIGHTS; i++)
    {
        ContentManager::AddSpotLight(i);
        ContentManager::SpotLights[std::to_string(i)]->SetColor(spotColor);
        ContentManager::SpotLights[std::to_string(i)]->SetPosition(spotPos);
        ContentManager::SpotLights[std::to_string(i)]->SetDirection(direction);
        GlobalLights.push_back(ContentManager::SpotLights[std::to_string(i)].get());
    }
}

void SceneManager::InitScene(Window& window)
{
    this->window = &window;
    InitHierarchyStructs();
    LoadEmptyTreeBasedOnLevels();
    LoadShaderSingletons();
    LoadCameraAndControllers();
    LoadGlobalLigths();
    LoadProjectionMatrix();
    InitFramebuffer();
    ContentManager::GlobalRenderer->InitUniformBufferObjects();
    ContentManager::GlobalRenderer->FillUboMatricesProjection(Projection);
    ContentManager::GlobalRenderer->FillUboDirLight(*ContentManager::DirectionalLights["0"]);
    LoadModelsAndSetPositions();
    ContentManager::GlobalRenderer->GetAllLoadedModels();
    FillSceneTree(RootNode);
}

void SceneManager::LoadCameraAndControllers()
{
    glm::vec3 mainCameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
    glm::vec3 mapCameraPos = glm::vec3(0.0f, 50.0f, 3.0f);

    glm::vec3 mainCameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 mapCameraFront = glm::vec3(0.0, -1.0f, 0.f);

    glm::vec3 camUp = glm::vec3(0.0f, 1.0f, 0.0f);

    Camera* BaseCamera = new Camera(mainCameraPos, mainCameraFront, camUp);
    Camera* SecondCamera = new Camera(mapCameraPos, mapCameraFront, camUp);
    ContentManager::AddCamera(BaseCamera, "main");
    ContentManager::AddCamera(SecondCamera, "second");

    ContentManager::AddController("main");
    ContentManager::Controllers["main"]->windowReference = ContentManager::mainWindow;
}

void SceneManager::LoadEmptyTreeBasedOnLevels()
{
    int level = 0;
    RootNode = new SceneNode(hierarchy[level].level);
    AddNode(RootNode, level);
}

void SceneManager::AddNode(SceneNode* node, int level)
{
    level++;

    if (level < hierarchy.size())
    {
        SceneNode* child = new SceneNode(hierarchy[level].level);
        node->AttatchChildNode(child);
        AddNode(child, level);
    }
}

void SceneManager::FillSceneTree(SceneNode* node)
{
    node->AttatchController(ContentManager::Controllers["main"]);

    for (int i = 0; i < GlobalLights.size(); i++)
    {
        node->AttatchLight(GlobalLights[i]);
    }

    for (auto* m : ContentManager::Entities[node->GetNodeLevel()])
    {
        node->AttatchEntity(m);
    }

    node->SetShaderMap(RootShaderMap);

    if (node->GetChildren().size() > 0)
    {
        for (int i = 0; i < node->GetChildren().size(); i++)
        {
            FillSceneTree(node->GetChildren().at(i));
        }
    }
}

void SceneManager::InitFramebuffer()
{
    //Regular FBO to create post process effects
    ContentManager::GlobalRenderer = new Renderer();
    ContentManager::GlobalRenderer->InitFrameBuffer();
    ContentManager::GlobalRenderer->InitRenderBuffer(ContentManager::FRAMEBUFFER_SCREEN_SIZE_X, ContentManager::FRAMEBUFFER_SCREEN_SIZE_Y);
    ContentManager::GlobalRenderer->InitFramebufferTexture();

    //Shadowmap FBO
    ContentManager::GlobalRenderer->InitDepthMapFbo();
    ContentManager::GlobalRenderer->BindDepthMapFramebuffer();
    ContentManager::GlobalRenderer->InitDepthMapTexture();
    ContentManager::GlobalRenderer->AttatchDepthMapToFramebuffer();
    ContentManager::GlobalRenderer->UnbindFramebuffer();

    //Enviroment Map FBO
    //ContentManager::GlobalRenderer->InitEnviromentFramebuffer();
    //ContentManager::GlobalRenderer->InitEnviromentRenderbuffer();
    //ContentManager::GlobalRenderer->InitEnviromentMapTexture();

    //To debug or create a small quad effect viewer:
    ContentManager::GlobalRenderer->InitFrameBufferScreenQuad();
    //ContentManager::GlobalRenderer->AttatchEnviromentMapToFramebuffer();
}

void SceneManager::SetGlobalLightUniforms(Shader& shader)
{
    for (int i = 0; i < GlobalLights.size(); i++)
    {
        GlobalLights[i]->SetUniforms(shader);
    }
}


void SceneManager::RenderSceneOnEnviromentMap(glm::vec3 modelOrigin)
{
    glm::vec3 targetVectors[6] = {
           glm::vec3(1.0f, 0.0f, 0.0f),  //#define GL_TEXTURE_CUBE_MAP_POSITIVE_X 0x8515
           glm::vec3(-1.0f, 0.0f, 0.0f), //#define GL_TEXTURE_CUBE_MAP_NEGATIVE_X 0x8516
           glm::vec3(0.0f, 1.0f, 0.0f),  //#define GL_TEXTURE_CUBE_MAP_POSITIVE_Y 0x8517
           glm::vec3(0.0f, -1.0f, 0.0f), //#define GL_TEXTURE_CUBE_MAP_NEGATIVE_Y 0x8518
           glm::vec3(0.0f, 0.0f, -1.0f),  //#define GL_TEXTURE_CUBE_MAP_NEGATIVE_Z 0x851A 
           glm::vec3(0.0f, 0.0f, 1.0f),  //#define GL_TEXTURE_CUBE_MAP_POSITIVE_Z 0x8519

    };

     glm::vec3 upVectors[6] = {
           glm::vec3(0.0f, -1.0f, 0.0f),
           glm::vec3(0.0f, -1.0f, 0.0f),
           glm::vec3(0.0f, 0.0f, 1.0f),
           glm::vec3(0.0f, 0.0f, -1.0f),
           glm::vec3(0.0f, -1.0f, 0.0f),   //#define GL_TEXTURE_CUBE_MAP_NEGATIVE_Z 0x851A 
           glm::vec3(0.0f, -1.0f, 0.0f),  //#define GL_TEXTURE_CUBE_MAP_POSITIVE_Z 0x8519 
    };

    glViewport(0,0, ContentManager::FRAMEBUFFER_SCREEN_SIZE_X, ContentManager::FRAMEBUFFER_SCREEN_SIZE_X);

    for (int i = 0; i < 6; i++)
    {
        glm::mat4 view = glm::mat4(1);
        view = glm::lookAt(modelOrigin, modelOrigin + targetVectors[i], upVectors[i]);

        ContentManager::GlobalRenderer->GetEnviromentMapTexture()->SetCubemapFaceToRenderOn(i);
        glClearColor(0, 0, 0, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

        //Deactivate reflective object to get a clean enviroment map
        DynamicReflectiveObject->SetModelIsActive(false);

        RootNode->UpdateNode(false, true, view);

        DynamicReflectiveObject->SetModelIsActive(true);

        if (!ContentManager::GlobalRenderer->screnShotTaken)
        {
            std::string filename;
            switch(i)
            {
            case 0:
                filename = "positive_x";
                break;
            case 1:
                filename = "negative_x";
                break;
            case 2:
                filename = "positive_y";
                break;
            case 3:
                filename = "negative_y";
                break;
            case 4:
                filename = "positive_z";
                break;
            case 5:
                filename = "negative_z";
                break;

            default:
                "print";
                break;
            }
            ContentManager::GlobalRenderer->ScreenShot(("D:/Projetos/c++/OpenGL/VoidEngine/src/" + filename + ".png").c_str(), ContentManager::mainWindow);
        }
    }

    ContentManager::GlobalRenderer->screnShotTaken = true;
    glViewport(0, 0, ContentManager::FRAMEBUFFER_SCREEN_SIZE_X, ContentManager::FRAMEBUFFER_SCREEN_SIZE_Y);
}

void SceneManager::DrawShadowMap()
{
    Shader* shader = RootShaderMap[eRenderMode::ShadowMap_Debug];
    shader->Activate();
    shader->SetUniformMatrix4fv("lightSpaceMatrix", ContentManager::LightSpaceMatrix);

    glViewport(0, 0, ContentManager::SHADOWMAP_RESOLUTION, ContentManager::SHADOWMAP_RESOLUTION);
    ContentManager::GlobalRenderer->BindDepthMapFramebuffer();
    glClear(GL_DEPTH_BUFFER_BIT);

    glCullFace(GL_FRONT); //Prevent Peter Pan effect on shadows
    ContentManager::GlobalRenderer->RenderAllEntities(shader);
    glCullFace(GL_BACK);

    ContentManager::GlobalRenderer->UnbindFramebuffer();


    glViewport(0, 0, ContentManager::FRAMEBUFFER_SCREEN_SIZE_X, ContentManager::FRAMEBUFFER_SCREEN_SIZE_Y);
}

void SceneManager::UpdateSceneComponents()
{
    ContentManager::GetGlobalRenderMode(ContentManager::Controllers["main"]);
    ContentManager::Controllers["main"]->GetMouseScreenPos();
    ContentManager::Controllers["main"]->GetInput();
    ContentManager::GlobalRenderer->GetInput();
}

void SceneManager::DrawToFramebuffer()
{
    //First pass
    ContentManager::GlobalRenderer->BindFrameBuffer();
    ContentManager::GlobalRenderer->AttatchTextureToFramebuffer();

    this->window->GL_ClearBuffers(0, 0, 0, 1.0f); //glClear Color, Stencil and Depth buffer

    //Draw to framebuffer texture
    RootNode->UpdateNode(false, false);

    //Clear and unbind the fbo
    ContentManager::GlobalRenderer->UnbindFramebuffer();

    this->window->GL_ClearBuffers(0, 0, 0, 1.0f); //glClear Color, Stencil and Depth buffer
}

void SceneManager::DrawToEnviromentMap()
{
    //Second pass: Enviroment map - Render the scene 6x  
    ContentManager::GlobalRenderer->BindEnviromentFramebuffer();

    RenderSceneOnEnviromentMap(DynamicReflectiveObject->GetWorldPosition()); //Render scene 6x

    //Clear and unbind the fbo
    ContentManager::GlobalRenderer->UnbindEnviromentFramebuffer();
    this->window->GL_ClearBuffers(0, 0, 0, 1.0f); //glClear Color, Stencil and Depth buffer
}

void SceneManager::DrawScene()
{
    //Draw Scene nodes recursively:
    RootNode->UpdateNode(true, false);
}

void SceneManager::DrawRotatingModel()
{

    glClear(GL_DEPTH_BUFFER_BIT);

    //Render rotating model
    ContentManager::GlobalRenderer->RenderDisplayModel(ContentManager::Shaders[eRenderMode::ModelDisplay]);

}

void SceneManager::DrawPostProcessTexture()
{
    //Draw post processing texture
    ContentManager::GlobalRenderer->RenderFramebuffer(*ContentManager::Shaders[eRenderMode::PostProcessing]);
}

void SceneManager::UpdateShadowMapView()
{
    glm::mat4 lightProjection = glm::ortho(-10.0f, 10.0f, -10.0f, 10.0f, 1.f, 20.5f);

    //Simple algorithm to update the light frustrum:
    glm::vec3 lightViewPosition = glm::vec3(7, 8, 1);

    float lightTileSize = 5.f;

    ////Only X and Z to move on a flat surface
    //int currentTileX = ContentManager::Cameras["main"]->CameraPos.x / lightTileSize;
    //int currentTileZ = ContentManager::Cameras["main"]->CameraPos.y / lightTileSize;

    //lightViewPosition.x += (currentTileX *= lightTileSize);
    //lightViewPosition.z += (currentTileZ *= lightTileSize);
    //

    glm::mat4 lightView = glm::lookAt(
        lightViewPosition, // try to update the light frustrum with the current camera pos?
        ContentManager::DirectionalLights["0"]->GetDirection(),
        glm::vec3(0, 1, 0)
    );

    ContentManager::LightSpaceMatrix = lightProjection * lightView;
}

void SceneManager::RenderScene()
{
    //Input updates
    UpdateSceneComponents();

    UpdateShadowMapView();

    DrawShadowMap();

    DrawToFramebuffer();
    
   // DrawToEnviromentMap();

    DrawScene();

    DrawRotatingModel();

    glDisable(GL_DEPTH_TEST);
    DrawPostProcessTexture();
    glEnable(GL_DEPTH_TEST);
}



void SceneManager::LoadProjectionMatrix()
{
    float near_plane = 0.1f, far_plane = 6000.f;

    //Camera Projection
    Projection = glm::mat4(1.0f);

    Projection = glm::perspective(glm::radians(45.0f), (float)ContentManager::FRAMEBUFFER_SCREEN_SIZE_X / ContentManager::FRAMEBUFFER_SCREEN_SIZE_Y, near_plane, far_plane);


    //Light Projection
    glm::mat4 lightProjection = glm::ortho(-10.0f, 10.0f, -10.0f, 10.0f, 1.f, 9.5f);

    glm::mat4 lightView = glm::lookAt(
        glm::vec3(7, 10, 1),
        ContentManager::DirectionalLights["0"]->GetDirection(),
        glm::vec3(0, 1, 0)
    );

    ContentManager::LightSpaceMatrix = lightProjection * lightView;

    //Cubemap aspect ratio and projection: 1:1, 90 radians
}

void SceneManager::InitHierarchyStructs()
{
    hierarchy.push_back(HierarchyLevel(eHierarchyLevel::NO_STENCIL_TEST));
    hierarchy.push_back(HierarchyLevel(eHierarchyLevel::SKY_BOX));
    hierarchy.push_back(HierarchyLevel(eHierarchyLevel::TRANSLUCID));
    hierarchy.push_back(HierarchyLevel(eHierarchyLevel::STENCIL_TEST));
}



