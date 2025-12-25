#include "camera.hpp"
#include <glm/ext.hpp>
#include <SFML/Window.hpp>

void Camera::update(float dt, sf::Window& window)

{
	sf::Vector2u winSize = window.getSize();

	// to set the mouse in the center
	sf::Vector2i center(winSize.x / 2, winSize.y / 2);
	sf::Vector2i mousePos = sf::Mouse::getPosition(window);
	sf::Mouse::setPosition(center, window);

	// to update the offest depending on the mouse position
	float offsetX = (mousePos.x - center.x) * mouseSensitivity;
	float offsetY = (center.y - mousePos.y) * mouseSensitivity;
	yaw += offsetX;
	pitch += offsetY;

	// constrains
	float maxPitch = 5.0f;
	if (pitch > maxPitch)
		pitch = maxPitch;
	if (pitch < -maxPitch)
		pitch = -maxPitch;

	// a matrix to update where the camera is looking
	glm::vec3 direction;
	direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	direction.y = sin(glm::radians(pitch));
	direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
	cameraFront = glm::normalize(direction);

	float velocity = speed * dt;

	// WASD control
	// cameraFront : to control forward and backward
	// cameraUp : to control up and down
	// right : to control left and right
	glm::vec3 right = glm::normalize(glm::cross(cameraFront, cameraUp)); // a perpendicular to both so it points to the right
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) // go forward
		cameraPos += cameraFront * velocity;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) // backward
		cameraPos -= cameraFront * velocity;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) // left
		cameraPos -= right * velocity;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) // right
		cameraPos += right * velocity;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))  // up
		cameraPos += cameraUp * velocity;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift)) // down
		cameraPos -= cameraUp * velocity;

	// the coordinates with the update
	glm::mat4 view = glm::lookAt(
		cameraPos,
		cameraPos + cameraFront,
		cameraUp
	);

	// projection matrix 
	// the value 110 : to see the room better
	float aspect = static_cast<float>(winSize.x) / static_cast<float>(winSize.y); // ratio
	glm::mat4 projection = glm::perspective(
		glm::radians(100.0f), aspect, 0.1f, 1000.0f);

	camera = projection * view;
}
