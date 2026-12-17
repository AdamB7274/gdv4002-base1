#include "Engine.h"
#include "player.h"
#include "Keys.h"
#include "Enemy.h"
//SECTION 9
//SECTION 9
//SECTION 9

glm::vec2 gravity = glm::vec2(0.0f, -0.0f);

//float anglesPerSecond = glm::radians(45.0f);

//float playerVelocity = 2.0f;

// Function prototypes

void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods);

float enemyPhase[3] = { 0.0f, 2.0f, 0.0f };

float enemyPhaseVelocity[3] = { glm::radians(150.0f), glm::radians(110.0f), glm::radians(90.0f) };

void myUpdate(GLFWwindow* window, double tDelta);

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


	// Player
	GLuint playerTexture = loadTexture("Resources\\Textures\\player1_ship.png");

	Player* mainPlayer = new Player(glm::vec2(-1.5f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), playerTexture, 1.0f, 2.0f);

	addObject("player", mainPlayer);


	// Enemies

	GLuint enemyTexture = loadTexture("Resources\\Textures\\alien01.png");

	Enemy* enemy1 = new Enemy(glm::vec2(0.0f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), enemyTexture, 0.0f, glm::radians(45.0f));

	Enemy* enemy2 = new Enemy(glm::vec2(1.0f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), enemyTexture, 0.0f, glm::radians(90.0f));

	Enemy* enemy3 = new Enemy(glm::vec2(2.0f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), enemyTexture, 0.0f, glm::radians(60.0f));

	addObject("enemy1", enemy1);

	addObject("enemy2", enemy2);

	addObject("enemy3", enemy3);

	//
	// Set callback functions
	//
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