#pragma once

#include <glm/glm.hpp>
#include <SFML/Window.hpp>

class Camera
{
public:
	// the camera stuff
	glm::vec3 cameraPos = { 0.0f, 0.0f, 0.0f }; // position
	glm::vec3 cameraFront = { 0.0f, 0.0f, -1.0f }; // look
	glm::vec3 cameraUp = { 0.0f, 1.0f, 0.0f }; // up

	float yaw = 0.0f; // looking left and right value (x,z)
	float pitch = 0.0f; // looking up and down value (y)

	float mouseSensitivity = 0.1f;
	float speed = 60.0f; // 60 per second

	glm::mat4 camera = { 1.0f };

    void update(float dt, sf::Window& window);
};
