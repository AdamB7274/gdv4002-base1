#include "Engine.h"
#include "player.h"
#include "Keys.h"
#include "Enemy.h"
#include "Emitter.h"
#include "Bullet.h"

// Function prototypes

void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods);

void myUpdate(GLFWwindow* window, double tDelta);

void deleteBullets(GLFWwindow* window, double tDelta)
{

	GameObjectCollection bullets = getObjectCollection("bullet");

	for (int i = 0; i < bullets.objectCount; i++)
	{
		if (bullets.objectArray[i] == nullptr)
		{
			continue;
		}
		if (bullets.objectArray[i]->position.y < -getViewplaneHeight() / 2.0f &&
			bullets.objectArray[i]->position.y > getViewplaneHeight() / 2.0f &&
			bullets.objectArray[i]->position.x < -getViewplaneHeight() / 2.0f &&
			bullets.objectArray[i]->position.x > getViewplaneHeight() / 2.0f)
		{
			deleteObject(bullets.objectArray[i]);
			getObject("bullet")->position.y = 0.0f;
		}
	}
	 
	
	////south
	//if (getObject("bullet")->position.y < -getViewplaneHeight() / 2.0f)
	//{
	//	deleteObject("bullet");
	//	getObject("bullet")->position.y = 0.0f;
	//}
	////north
	//if (getObject("bullet")->position.y > getViewplaneHeight() / 2.0f)
	//{
	//	deleteObject("bullet");
	//	getObject("bullet")->position.y = 0.0f;
	//}
	////west
	//if (getObject("bullet")->position.x < -getViewplaneHeight() / 2.0f)
	//{
	//	deleteObject("bullet");
	//	getObject("bullet")->position.x = 0.0f;
	//}
	////east
	//if (getObject("bullet")->position.x > getViewplaneHeight() / 2.0f)
	//{
	//	deleteObject("bullet");
	//	getObject("bullet")->position.x = 0.0f;
	//}
}

// Global Variables

glm::vec2 gravity = glm::vec2(0.0f, -0.0f);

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
	// rendering properties
	//
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthFunc(GL_ALWAYS);

	


	//
	// Setup game scene objects here
	//

	//Emitter* emitter = new Emitter(glm::vec2(0.0f, getViewplaneHeight() / 2.0f * 1.2f), glm::vec2(getViewplaneWidth() / 2.0f, 0.0f), 0.05f);

	//addObject("emitter", emitter);


	// Player
	GLuint playerTexture = loadTexture("Resources\\Textures\\player1_ship.png");

	Player* mainPlayer = new Player(glm::vec2(0.0f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), playerTexture, 1.0f, 2.0f);

	addObject("player", mainPlayer);

	
	// Enemies

	GLuint enemyTexture = loadTexture("Resources\\Textures\\astroid.png");

	Enemy* enemy1 = new Enemy(glm::vec2(0.0f, 2.0f), 0.0f, glm::vec2(0.5f, 0.5f), enemyTexture, 0.0f, glm::radians(0.0f), 1.0f);

	Enemy* enemy2 = new Enemy(glm::vec2(-2.0f, 2.0f), 0.0f, glm::vec2(0.5f, 0.5f), enemyTexture, 0.0f, glm::radians(90.0f), 1.0f);

	Enemy* enemy3 = new Enemy(glm::vec2(2.0f, 2.0f), 0.0f, glm::vec2(0.5f, 0.5f), enemyTexture, 0.0f, glm::radians(0.0f), 1.0f);

	Enemy* enemy4 = new Enemy(glm::vec2(0.0f, -2.0f), 0.0f, glm::vec2(0.5f, 0.5f), enemyTexture, 0.0f, glm::radians(0.0f), 1.0f);

	Enemy* enemy5 = new Enemy(glm::vec2(-2.0f, -2.0f), 0.0f, glm::vec2(0.5f, 0.5f), enemyTexture, 0.0f, glm::radians(0.0f), 1.0f);

	Enemy* enemy6 = new Enemy(glm::vec2(2.0f, -2.0f), 0.0f, glm::vec2(0.5f, 0.5f), enemyTexture, 0.0f, glm::radians(0.0f), 1.0f);

	addObject("enemy1", enemy1);

	addObject("enemy2", enemy2);

	addObject("enemy3", enemy3);

	addObject("enemy4", enemy4);

	addObject("enemy5", enemy5);

	addObject("enemy6", enemy6);

	//
	// Set callback functions
	//
	setKeyboardHandler(myKeyboardHandler);

	// Enter main loop - this handles update and render calls
	listGameObjectKeys();
	listObjectCounts();
	setUpdateFunction(deleteBullets, false);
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

		case GLFW_KEY_SPACE:
			keys[Key::SPACE] = true;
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

		case GLFW_KEY_SPACE:
			keys[Key::SPACE] = false;
			break;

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