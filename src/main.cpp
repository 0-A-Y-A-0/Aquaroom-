#include <glad/glad.h>
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/OpenGL.hpp>
#include <glm/glm.hpp>
#include <glm/ext.hpp>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/io.hpp>

#include <string>
#include <vector>
#include <iostream>

#include "basic-shape.hpp"
#include "textured-shape.hpp"

// IMPORTANT !!! : press ESC to exit 

// our includes
#include "camera.hpp"
#include "our_shapes.hpp"
#include "our_texture.hpp"


class Application
{
public:
	// the shapes
	Example::BasicShape walls;
	Example::TexturedShape floor;
	Example::TexturedShape painting1;
	Example::TexturedShape painting2;
	Example::TexturedShape painting3;
	Example::TexturedShape painting4;

	// transforms
	glm::mat4 roomTransform = { 1.0f };
	glm::mat4 paintingsTransfrom = { 1.0f };

	// it's a Camera class for the camera :)
	Camera camera;

	// the textures
	GLuint floorTexture = 0;
	GLuint painting1Texture = 0;
	GLuint painting2Texture = 0;
	GLuint painting3Texture = 0;
	GLuint painting4Texture = 0;

	void onInit()
	{
		// loading textures
		floorTexture = loadTextureFromFile("assets/floor.jpg");
		painting1Texture = loadTextureFromFile("assets/painting1.jpg");
		painting2Texture = loadTextureFromFile("assets/painting2.jpg");
		painting3Texture = loadTextureFromFile("assets/painting3.jpg");
		painting4Texture = loadTextureFromFile("assets/painting4.jpg");

		// creating the room and paintings
		walls = Shapes::createWalls();
		floor = Shapes::createFloor();
		painting1 = Shapes::createPainting1();
		painting2 = Shapes::createPainting2();
		painting3 = Shapes::createPainting3();
		painting4 = Shapes::createPainting4();

		// scaling the room
		roomTransform = glm::identity<glm::mat4>();
		roomTransform = glm::scale(roomTransform, glm::vec3(70.0f, 70.0f, 70.0f));
	}

	void onUpdate(float t, float dt)
	{
		// nothing to write here :(
	}

	void onDraw(float t, float dt)
	{
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// the floor
		glBindTexture(GL_TEXTURE_2D, floorTexture);
		setTextureWrap(GL_REPEAT, GL_REPEAT);
		floor.render(roomTransform, camera.camera);

		// the well chosen paintings
		glBindTexture(GL_TEXTURE_2D, painting1Texture);
		setTextureWrap(GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE);
		painting1.render(paintingsTransfrom, camera.camera);

		glBindTexture(GL_TEXTURE_2D, painting2Texture);
		painting2.render(paintingsTransfrom, camera.camera);

		glBindTexture(GL_TEXTURE_2D, painting3Texture);
		painting3.render(paintingsTransfrom, camera.camera);

		glBindTexture(GL_TEXTURE_2D, painting4Texture);
		painting4.render(paintingsTransfrom, camera.camera);

		// the room
		walls.render(roomTransform, camera.camera);
	}

	void onExit()
	{
		// delete all the textures
		deleteTexture(floorTexture);
		deleteTexture(painting1Texture);
		deleteTexture(painting2Texture);
		deleteTexture(painting3Texture);
		deleteTexture(painting4Texture);
	}

	void updateCamera(float t, float dt)
	{
		// camera and movement 
		camera.update(dt, window);
	}


	sf::Window window;

	void initializeWindowAndGraphics(sf::Vector2u windowSize, const sf::String windowTitle)
	{
		sf::ContextSettings contextSettings;
		contextSettings.depthBits = 24;
		contextSettings.majorVersion = 3;
		contextSettings.minorVersion = 3;
		contextSettings.attributeFlags = sf::ContextSettings::Attribute::Default;

		window.create(
			sf::VideoMode(windowSize), windowTitle,
			sf::Style::Default, sf::State::Windowed,
			contextSettings
		);
		window.setVerticalSyncEnabled(true);

		// cursor settings
		window.setMouseCursorVisible(false);
		window.setMouseCursorGrabbed(true);

		if (!gladLoadGL()) {
			std::cerr << "Failed to initialize GLAD (OpenGL)!" << std::endl;
			std::exit(-1);
		}

		glEnable(GL_DEPTH_TEST);
	}


	sf::Clock t_clock; 
	sf::Clock dt_clock;

	void runEventLoop()
	{
		onInit();

		bool running = true;
		while (running)
		{
			while (const std::optional event = window.pollEvent())
			{
				if (event->is<sf::Event::Closed>())
					running = false;
				else if (const auto* resized = event->getIf<sf::Event::Resized>())
					glViewport(0, 0, resized->size.x, resized->size.y);

				else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
				{
					// press ESC to exit 
					if (key->code == sf::Keyboard::Key::Escape)
						running = false;
				}

			}

			float t = t_clock.getElapsedTime().asSeconds();
			float dt = dt_clock.getElapsedTime().asSeconds();
			dt_clock.restart();

			updateCamera(t, dt);

			onUpdate(t, dt);
			onDraw(t, dt);

			window.display();
		}

		onExit();
	}
};

int main(int argc, char** args)
{
	Application application;
	application.initializeWindowAndGraphics(
		{ 800, 600 }, "OpenGL Application (SFML, CMake)");
	application.runEventLoop();
}
