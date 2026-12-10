#ifndef CAMERA_CLASS_H
#define CAMERA_CLASS_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "../OpenGL/Window.h"
#include "../Helper/InputManager.h"
#include "../Helper/eCameraMode.h"


class SpotLight;


class Camera
{
private:

	float Pitch = 0.0f;
	float LastX = 650;
	float LastY = 600;
	float MoveSpeed = 10;
	bool FirstMouseMovement = true;
	glm::vec3 topDownDirection = glm::vec3(-0.00205945, -0.765213 ,-0.643773);
	glm::vec3 topDownPosition = glm::vec3(0, 10, 0);
	glm::mat4 Projection = glm::mat4(1.f);
	float fov = 45.f;
	float nearPlane = 0.1f;
	float farPlane = 6000.f;

public:
	float Yaw = -90.0f;
	eCameraMode mode = eCameraMode::Free;
	float cameraLight = 1;
	void SetSpotLight();
	Camera(glm::vec3& camPos, glm::vec3& camFront, glm::vec3& camUp);
	void SetPos(glm::vec3& pos);
	void SetFront(glm::vec3& front);
	void SetUp(glm::vec3& up);
	glm::vec3 CameraPos;
	glm::vec3 CameraFront;
	glm::vec3 CameraUp;
	glm::mat4 CalculateView();
	glm::mat4& GetProjection();
	float& GetFov();
	float& GetNearPlane();
	float& GetFarPlane();
	void CalculateProjection();

	bool GetIsPaused();
	void SetIsPaused(bool isPaused);

	void InitTopDownCamera();
	void HandleMouseInput(double xpos, double ypos, bool costraintOnPitch=true);

	void CalculateDirection(float xoffset, float yoffset, bool constraintOnPitch);
	void CalculateDirectionYawOnly(float newYaw);

	void SetMoveSpeed(float newSpeed);
	void HandleKeybordInput(InputManager* controller);
	void Turn(float degrees);
	glm::mat4 Update(InputManager* controller);
};





#endif
