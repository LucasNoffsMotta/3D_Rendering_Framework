#pragma once
#include "Shader.h"
#include "Mesh.h"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include "../Helper/InputManager.h"
#include "Camera.h"

enum ePrimitive :uint8_t
{
    Quad,
    CubeMap,
    Cube
};

class Model
{
private:
    // model data

    std::vector<Mesh> meshes;
    std::string directory;
    std::vector<Texture> textures_loaded;
    void loadModel(std::string path);
    void processNode(aiNode* node, const aiScene* scene);
    Mesh processMesh(aiMesh* mesh, const aiScene* scene);
    void SetUpMeshesInstancedVao(int amount);
    void InitInstancesTranslations(float offSet);
    std::vector<Vertex> LoadCustomPrimitiveMesh(ePrimitive primitive, float uvFactor);

    std::vector<Texture> loadMaterialTextures(aiMaterial* mat, aiTextureType type, eTextureType eType);

    float Roll = 0.f;
    float Pitch = 0.f;
    float Yaw = 270.f;
    bool isActive = true;




public:


    Model(const char* path)
    {
        loadModel(path);
    }


    bool& GetModelIsActive() { return this->isActive; };
    void SetModelIsActive(bool isActive) { this->isActive = isActive; };
    Model();
    void Load2DQuadTextureMesh(std::string filePath, float uvFactor);
    void Load2DQuadTextureMesh(Texture& texture, float shinines ,float uvFactor);
    void Load3DCubeMap(Texture& texture);
    void Load3DCube(const char* texturePath);

    float& GetRoll() { return this->Roll; };
    float& GetYaw() { return this->Yaw; };
    float& GetPitch() { return this->Pitch; };

    void SetNewTexturelForSingleMesh(int meshIndex, int textureIndex, Texture& newTexture);
    void PushNewTexture(Texture& newTexture);
    //void SetFramebufferTexture(Texture& texture);
    bool useInstanced;
    void Draw(Shader& shader);
    void CreateInstancedModelMatrices(int amount);

    std::vector<Mesh>& GetMeshes();

    void RotatePitch(float offSet);
    void RotateYaw(float offSet);
    void RotateRoll(float offSet);

    //Instancing:
    glm::mat4* modelMatrices;  //Large object array 
    glm::vec3* instancesTranslationPtr;   //Large object array 
    int instancesAmmount;


    void SetUseInstanced(int amount, float offSet);


};