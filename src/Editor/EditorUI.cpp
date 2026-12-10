#include "EditorUI.h"


// Helper to wire demo markers located in code to an interactive browser (e.g. https://pthom.github.io/imgui_explorer)
#if IMGUI_VERSION_NUM >= 19263
namespace ImGui { extern IMGUI_API void DemoMarker(const char* file, int line, const char* section); }
#define IMGUI_DEMO_MARKER(section)  do { ImGui::DemoMarker("imgui_demo.cpp", __LINE__, section); } while (0)
#endif

//Menu / UI Options:
//Lights
//Light color
//Light position


//Camera speed

const int LIGHT_MENU_SIZE = 300;

void EditorUI::InitUI()
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(ContentManager::mainWindow, true);          // Second param install_callback=true will install GLFW callbacks and chain to existing ones.
    ImGui_ImplOpenGL3_Init();
    SetUpStyle();
}

void EditorUI::ShowMainMenu()
{
    IMGUI_DEMO_MARKER("Examples/Menu");
    //ImGui::MenuItem("(demo menu)", NULL, false, false);
    //if (ImGui::MenuItem("New")) {  }
    //if (ImGui::MenuItem("Open", "Ctrl+O")) {}
    //if (ImGui::BeginMenu("Open Recent"))
    //{
    //    ImGui::MenuItem("fish_hat.c");
    //    ImGui::MenuItem("fish_hat.inl");
    //    ImGui::MenuItem("fish_hat.h");
    //    if (ImGui::BeginMenu("More.."))
    //    {
    //        ImGui::MenuItem("Hello");
    //        ImGui::MenuItem("Sailor");
    //        if (ImGui::BeginMenu("Recurse.."))
    //        {
    //            ShowExampleMenuFile();
    //            ImGui::EndMenu();
    //        }
    //        ImGui::EndMenu();
    //    }
    //    ImGui::EndMenu();
    //}
    //if (ImGui::MenuItem("Save", "Ctrl+S")) {}
    //if (ImGui::MenuItem("Save As..")) {}

    //ImGui::Separator();

    /*
    // LIGHT OPTIONS
    */

    if (ImGui::BeginMenu("Light Options"))
    {
        ImGui::BeginChild("child", ImVec2(LIGHT_MENU_SIZE, LIGHT_MENU_SIZE), ImGuiChildFlags_Borders);

        for (int i = 0; i < ContentManager::MAX_POINT_LIGHTS; i++)
        {
            std::string id = std::to_string(i);
            ImGui::Text("Point Light %id", id);
            ImGui::Text("Color %id", id);
            EditorUI::CreateLightColorOptions(id, ContentManager::PointLights[id]->GetColor());
            EditorUI::CreateLightDiffuseOptions(id, ContentManager::PointLights[id]->GetDiffuse());
            EditorUI::CreateLightSpecularOptions(id, ContentManager::PointLights[id]->GetSpecular());
            EditorUI::CreateLightAmbientOptions(id, ContentManager::PointLights[id]->GetAmbient());
            ImGui::Text("Attenuation %id", id);
            EditorUI::CreateLightLinearAttenuationOption(id);
            EditorUI::CreateLightQuadraticAttenuationOption(id);
            ImGui::Separator();
        }

        ///DIR LIGHT

        ImGui::Text("Direct Light");
        ImGui::Text("Color");
        EditorUI::CreateLightDiffuseOptions("DirectLightDiffuse", ContentManager::DirectionalLights["0"]->GetDiffuse());
        EditorUI::CreateLightSpecularOptions("DirectLightSpecular", ContentManager::DirectionalLights["0"]->GetSpecular());
        EditorUI::CreateLightAmbientOptions("DirectLightAmbient", ContentManager::DirectionalLights["0"]->GetAmbient());

        ImGui::Text("Direction");
        EditorUI::CreateLightDirectionOptions("Direction");

        ImGui::EndChild();
        ImGui::EndMenu();
    }

    /*
    //  CAMERA OPTIONS
    */

    if (ImGui::BeginMenu("Camera Options"))
    {
        CreateCameraOptions();
        ImGui::EndMenu();
    }

    ImGui::Separator();

    /*
    //  ENTITY OPTIONS
    */

    if (ImGui::BeginMenu("Entity Options"))
    {
        CreateEntitiesSelectionOptions();
        ImGui::EndMenu();
    }

    /*
    *  SHADOW MAP OPTIONS
    */

    if (ImGui::BeginMenu("Shadow Map Options"))
    {
        ImGui::InputFloat("Light Frustrum Position X: ", &ContentManager::DirectionalLights["0"]->GetFrustrumPosition().x);
        ImGui::InputFloat("Light Frustrum Position Y: ", &ContentManager::DirectionalLights["0"]->GetFrustrumPosition().y);
        ImGui::InputFloat("Light Frustrum Position Z: ", &ContentManager::DirectionalLights["0"]->GetFrustrumPosition().z);
        ImGui::EndMenu();
    }


  

    //if (ImGui::BeginMenu("Colors"))
    //{
    //    IMGUI_DEMO_MARKER("Examples/Menu/Colors");
    //    float sz = ImGui::GetTextLineHeight();
    //    for (int i = 0; i < ImGuiCol_COUNT; i++)
    //    {
    //        const char* name = ImGui::GetStyleColorName((ImGuiCol)i);
    //        ImVec2 p = ImGui::GetCursorScreenPos();
    //        ImGui::GetWindowDrawList()->AddRectFilled(p, ImVec2(p.x + sz, p.y + sz), ImGui::GetColorU32((ImGuiCol)i));
    //        ImGui::Dummy(ImVec2(sz, sz));
    //        ImGui::SameLine();
    //        ImGui::MenuItem(name);
    //    }
    //    ImGui::EndMenu();
    //}

    ImGui::Separator();
}

void EditorUI::ShowExampleMenuFile()
{
    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("File"))
        {
            IMGUI_DEMO_MARKER("Menu/File");
            ShowExampleMenuFile();
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Edit"))
        {
            IMGUI_DEMO_MARKER("Menu/Edit");
            if (ImGui::MenuItem("Undo", "Ctrl+Z")) {}
            if (ImGui::MenuItem("Redo", "Ctrl+Y", false, false)) {} // Disabled item
            ImGui::Separator();
            if (ImGui::MenuItem("Cut", "Ctrl+X")) {}
            if (ImGui::MenuItem("Copy", "Ctrl+C")) {}
            if (ImGui::MenuItem("Paste", "Ctrl+V")) {}
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }
}

void EditorUI::StartUIFrame()
{
    // Start the Dear ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

}

void EditorUI::EndUIFrame()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void EditorUI::ClearResources()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void EditorUI::CreateLightColorOptions(std::string id, glm::vec3& rgb)
{
    std::string colorId = ("Color R##" + id);
    ImGui::SliderFloat(colorId.c_str(), &rgb.x, 0.0f, 1.f);

    colorId = ("Color G##" + id);
    ImGui::SliderFloat(colorId.c_str(), &rgb.y, 0.0f, 1.f);

    colorId = ("Color B##" + id);
    ImGui::SliderFloat(colorId.c_str(), &rgb.z, 0.0f, 1.f);
}

void EditorUI::CreateLightDiffuseOptions(std::string id, glm::vec3& rgb)
{
    std::string colorId = ("Diffuse R##" + id);
    ImGui::SliderFloat(colorId.c_str(), &rgb.x, 0.0f, 1.f);

    colorId = ("Diffuse G##" + id);
    ImGui::SliderFloat(colorId.c_str(), &rgb.y, 0.0f, 1.f);

    colorId = ("Diffuse B##" + id);
    ImGui::SliderFloat(colorId.c_str(), &rgb.z, 0.0f, 1.f);
}

void EditorUI::CreateLightSpecularOptions(std::string id, glm::vec3& rgb)
{
    std::string colorId = ("Specular R##" + id);
    ImGui::SliderFloat(colorId.c_str(), &rgb.x, 0.0f, 1.f);

    colorId = ("Specular G##" + id);
    ImGui::SliderFloat(colorId.c_str(), &rgb.y, 0.0f, 1.f);

    colorId = ("Specular B##" + id);
    ImGui::SliderFloat(colorId.c_str(), &rgb.z, 0.0f, 1.f);
}

void EditorUI::CreateLightAmbientOptions(std::string id, glm::vec3& rgb)
{
    std::string colorId = ("Ambient R##" + id);
    ImGui::SliderFloat(colorId.c_str(), &rgb.x, 0.0f, 1.f);

    colorId = ("Ambient G##" + id);
    ImGui::SliderFloat(colorId.c_str(), &rgb.y, 0.0f, 1.f);

    colorId = ("Ambient B##" + id);
    ImGui::SliderFloat(colorId.c_str(), &rgb.z, 0.0f, 1.f);
}

void EditorUI::CreateLightDirectionOptions(std::string id)
{
    glm::vec3 newDir = ContentManager::DirectionalLights["0"]->GetDirection();

    ImGui::SliderFloat("X: ", &newDir.x, -1, 0);
    ImGui::SliderFloat("Y: ", &newDir.y, -1 , 0);
    ImGui::SliderFloat("Z: ", &newDir.z, -1 , 0);

    ContentManager::DirectionalLights["0"]->SetDirection(newDir) ;
}

void EditorUI::CreateLightLinearAttenuationOption(std::string id)
{
    std::string LinearID = ("Linear R##" + id);
    ImGui::InputFloat(LinearID.c_str(), &ContentManager::PointLights[id]->GetLinear(), 0.09f);
}

void EditorUI::CreateLightQuadraticAttenuationOption(std::string id)
{
    std::string LinearID = ("Quadratic R##" + id);
    ImGui::InputFloat(LinearID.c_str(), &ContentManager::PointLights[id]->GetQuadratic(), 0.032f);
}

void EditorUI::CreateEntitiesSelectionOptions()
{
    for (int i = 0; i < ContentManager::GLOBAL_ENTITY_ID_COUNTER; i++)
    {
        std::string label = ("Entity " + std::to_string(i) + "Set Is Active " + std::to_string(i));
        ImGui::Checkbox(label.c_str(), &ContentManager::GetEntityByID(i)->GetModelIsActive());
        CreateMeshReflectiveSliderOptions(ContentManager::GetEntityByID(i));
        CreateRotateEntityOptions(ContentManager::GetEntityByID(i));
    }
}

void EditorUI::CreateMeshReflectiveSliderOptions(Entity* entity)
{
    for (int i = 0; i < entity->GetModel()->GetMeshes().size(); i++)
    {
        std::string mesh = ("Mesh ##" + std::to_string(entity->GetID()) + std::to_string(i) + " - Set Shininess");
        ImGui::SliderFloat(mesh.c_str(), &entity->GetModel()->GetMeshes().at(i).material.GetShininess(), 0, 1000);
    }
}

void EditorUI::CreateRotateEntityOptions(Entity* entity)
{
    ImGui::Text(std::string("Rotate Roll angle").c_str());
    ImGui::SliderFloat(std::to_string(entity->GetID()).c_str(), &entity->GetModel()->GetRoll(), 0.f, 360.f);
}

void EditorUI::CreateCameraOptions()
{
    static bool mouseEnabled = true;
    ImGui::MenuItem("Mouse Enabled", "", &mouseEnabled);
    ContentManager::IsMouseEnabled = mouseEnabled;

    static float f = 10.f;
    static int n = 0;
    ImGui::SliderFloat("Camera Speed", &f, 0.0f, 10000.0f);
    ContentManager::Cameras["main"]->SetMoveSpeed(f);

    ImGui::InputFloat("Speed", &f, 0.1f);
    ImGui::SliderFloat("Field Of View: ", &ContentManager::Cameras["main"]->GetFov(), 1.f, 360.f);
    ImGui::SliderFloat("Near Plane: ", &ContentManager::Cameras["main"]->GetNearPlane(), 1.f, 10.f);
    ImGui::SliderFloat("Far Plane: ", &ContentManager::Cameras["main"]->GetFarPlane(), 100.f, 10000.f);
}

void EditorUI::ShowAppInfo()
{
    Camera* cam = ContentManager::Cameras["main"];
    glm::vec3 camPos = cam->CameraPos;
    if (ImGui::BeginMenu("Info"))
    {
        ImGui::Text(std::string("FPS: " + TimeHelper::PrintFPS()).c_str());
        ImGui::Separator();
        ImGui::Text(std::string("Camera X: " + std::to_string(cam->CameraPos.x)).c_str());
        ImGui::Text(std::string("Camera Y: " + std::to_string(cam->CameraPos.y)).c_str());
        ImGui::Text(std::string("Camera Z: " + std::to_string(cam->CameraPos.z)).c_str());
        ImGui::Separator();
        ImGui::Text(std::string("Camera Direction X: " + std::to_string(cam->CameraFront.x)).c_str());
        ImGui::Text(std::string("Camera Direction Y: " + std::to_string(cam->CameraFront.y)).c_str());
        ImGui::Text(std::string("Camera Direction Z: " + std::to_string(cam->CameraFront.z)).c_str());
        ImGui::EndMenu();
    }
}

void EditorUI::ShowMainMenuBar()
{
    ImGui::BeginMainMenuBar();
    EditorUI::ShowAppInfo();
    EditorUI::ShowMainMenu();
    ImGui::EndMainMenuBar();
}

void EditorUI::SetUpStyle()
{
    ImGuiStyle& style = ImGui::GetStyle();
    style.Alpha = 0.8f;
    style.FrameRounding = 3.0f;
    style.Colors[ImGuiCol_Text] = ImVec4(0.00f, 0.00f, 0.00f, 1.00f);
    style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.60f, 0.60f, 0.60f, 1.00f);
    style.Colors[ImGuiCol_WindowBg] = ImVec4(0.94f, 0.94f, 0.94f, 0.94f);
    style.Colors[ImGuiCol_PopupBg] = ImVec4(1.00f, 1.00f, 1.00f, 0.94f);
    style.Colors[ImGuiCol_Border] = ImVec4(0.00f, 0.00f, 0.00f, 0.39f);
    style.Colors[ImGuiCol_BorderShadow] = ImVec4(1.00f, 1.00f, 1.00f, 0.10f);
    style.Colors[ImGuiCol_FrameBg] = ImVec4(1.00f, 1.00f, 1.00f, 0.94f);
    style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.26f, 0.59f, 0.98f, 0.40f);
    style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.26f, 0.59f, 0.98f, 0.67f);
    style.Colors[ImGuiCol_TitleBg] = ImVec4(0.96f, 0.96f, 0.96f, 1.00f);
    style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(1.00f, 1.00f, 1.00f, 0.51f);
    style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.82f, 0.82f, 0.82f, 1.00f);
    style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.86f, 0.86f, 0.86f, 1.00f);
    style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.98f, 0.98f, 0.98f, 0.53f);
    style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.69f, 0.69f, 0.69f, 1.00f);
    style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.59f, 0.59f, 0.59f, 1.00f);
    style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.49f, 0.49f, 0.49f, 1.00f);
    style.Colors[ImGuiCol_CheckMark] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.24f, 0.52f, 0.88f, 1.00f);
    style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    style.Colors[ImGuiCol_Button] = ImVec4(0.26f, 0.59f, 0.98f, 0.40f);
    style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.06f, 0.53f, 0.98f, 1.00f);
    style.Colors[ImGuiCol_Header] = ImVec4(0.26f, 0.59f, 0.98f, 0.31f);
    style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.26f, 0.59f, 0.98f, 0.80f);
    style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    style.Colors[ImGuiCol_ResizeGrip] = ImVec4(1.00f, 1.00f, 1.00f, 0.50f);
    style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.26f, 0.59f, 0.98f, 0.67f);
    style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.26f, 0.59f, 0.98f, 0.95f);
    style.Colors[ImGuiCol_PlotLines] = ImVec4(0.39f, 0.39f, 0.39f, 1.00f);
    style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.00f, 0.43f, 0.35f, 1.00f);
    style.Colors[ImGuiCol_PlotHistogram] = ImVec4(0.90f, 0.70f, 0.00f, 1.00f);
    style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.00f, 0.60f, 0.00f, 1.00f);
    style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.26f, 0.59f, 0.98f, 0.35f);
}

