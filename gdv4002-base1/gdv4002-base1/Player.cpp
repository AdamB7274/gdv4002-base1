#include "Player.h"
#include "Keys.h"
#include <bitset>

extern std::bitset<5> keys;

Player::Player(glm::vec2 initPosition, float initOrientaion, glm::vec2 initSize, GLuint initTextureID, float initialPlayerSpeed) : GameObject2D(initPosition, initOrientaion, initSize, initTextureID)
{
	playerSpeed = initialPlayerSpeed;
}

void Player::update(double tDelta)
{
	if (keys.test(Key::W) == true)
	{
		position.y += playerSpeed * (float)tDelta;
	}

	if (keys.test(Key::S) == true)
	{
		position.y -= playerSpeed * (float)tDelta;
	}

	if (keys.test(Key::A) == true)
	{
		position.x -= playerSpeed * (float)tDelta;
	}
	
	if (keys.test(Key::D) == true)
	{
		position.x += playerSpeed * (float)tDelta;
	}
}

	//float rotationSpeed = glm::radians(90.0f);

	//static float playerSpeed = 1.0f; //distance per second

	//GameObject2D* player = getObject("player");

	//float directionX = cos(player->orientation);

	//float directionY = sin(player->orientation);

//	if (keys.test(Key::W) == true)
//	{
//		player->position.x += directionX * (float)tDelta;
//		player->position.y += directionY * (float)tDelta;
//	}
//
//	if (keys.test(Key::S) == true)
//	{
//		player->position.x -= directionX * (float)tDelta;
//		player->position.y -= directionY * (float)tDelta;
//	}
//	
//	if (keys.test(Key::A) == true)
//	{
//		player->orientation += rotationSpeed * (float)tDelta;
//	}
//
//	if (keys.test(Key::D) == true)
//	{
//		player->orientation -= rotationSpeed * (float)tDelta;
//	}
//
//}