#include "Engine.h"
#include "Keys.h"
#include <bitset>
SECTION 7
float anglesPerSecond = glm::radians(45.0f);

float playerVelocity = 2.0f;

// Function prototypes

float enemyPhase[3] = { 0.0f, 2.0f, 0.0f };
float enemyPhaseVelocity[3] = { glm::radians(150.0f), glm::radians(110.0f), glm::radians(90.0f) };

void myUpdate(GLFWwindow* window, double tDelta);

void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods);

// Global Variables

std::bitset<5> keys{ 0x0 };

int main(void) 
{

	// Initialise the engine (create window, setup OpenGL backend)
	int initResult = engineInit("GDV4002 - Applied Maths for Games", 1024, 1024);

	// If the engine initialisation failed report error and exit
	if (initResult != 0) {

		fprintf(stderr, "Cannot setup game window!!!\n");
		return initResult; // exit if setup failed
	}

	//
	// Setup game scene objects here
	//

	addObject("player", glm::vec2(-1.0f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), "resources\\Textures\\player1_ship.png");

	addObject("enemy", glm::vec2(0.0f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), "resources\\Textures\\alien01.png");
	addObject("enemy", glm::vec2(1.0f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), "resources\\Textures\\alien01.png");
	addObject("enemy", glm::vec2(2.0f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), "resources\\Textures\\alien01.png");

	//
	// Set callback functions
	//


	setUpdateFunction(myUpdate);
	setKeyboardHandler(myKeyboardHandler);

	// Enter main loop - this handles update and render calls
	listGameObjectKeys();
	listObjectCounts();
	engineMainLoop();

	// When we quit (close window for example), clean up engine resources
	engineShutdown();

	// return success :)
	return 0;
}
	      





void myUpdate(GLFWwindow* window, double tDelta)
{
	//enemy movement

	GameObjectCollection enemies = getObjectCollection("enemy");

	for (int i = 0; i < enemies.objectCount; i++)
	{
		enemies.objectArray[i]->position.y = sinf(enemyPhase[i]);

		enemyPhase[i] += enemyPhaseVelocity[i] * tDelta;
	}






	//player movement

	float rotationSpeed = glm::radians(90.0f);

	static float playerSpeed = 1.0f; //distance per second

	GameObject2D* player = getObject("player");

	float directionX = cos(player->orientation);

	float directionY = sin(player->orientation);

	if (keys.test(Key::W) == true)
	{
		player->position.x += directionX * (float)tDelta;
		player->position.y += directionY * (float)tDelta;
	}

	if (keys.test(Key::S) == true)
	{
		player->position.x -= directionX * (float)tDelta;
		player->position.y -= directionY * (float)tDelta;
	}
	
	if (keys.test(Key::A) == true)
	{
		player->orientation += rotationSpeed * (float)tDelta;
	}

	if (keys.test(Key::D) == true)
	{
		player->orientation -= rotationSpeed * (float)tDelta;
	}

}



//key inputs

void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	//was a key pressed?
	if (action == GLFW_PRESS)
	{

		//which key?
		switch (key)
		{
			//key pressed events here

		case GLFW_KEY_ESCAPE:
			//was escape pressed? - quit

			glfwSetWindowShouldClose(window, true);
			break;

		case GLFW_KEY_W:
			keys[Key::W] = true;
			break;

		case GLFW_KEY_S:
			keys[Key::S] = true;
			break;

		case GLFW_KEY_A:
			keys[Key::A] = true;
			break;

		case GLFW_KEY_D:
			keys[Key::D] = true;
			break;
		}
	}
		//was a key released?
	else if (action == GLFW_RELEASE)
	{
		//which key?
		switch (key)
		{
			//key release events here

		case GLFW_KEY_W:
			keys[Key::W] = false;
			break;

		case GLFW_KEY_S:
			keys[Key::S] = false;
			break;

		case GLFW_KEY_A:
			keys[Key::A] = false;
			break;

		case GLFW_KEY_D:
			keys[Key::D] = false;
			break;
		}
	}
}