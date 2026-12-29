#include "Player.h"
#include "Keys.h"
#include <bitset>
#include "Engine.h"
#include "Bullet.h"

extern std::bitset<5> keys;

extern glm::vec2 gravity;

Player::Player(glm::vec2 initPosition, float initOrientaion, glm::vec2 initSize, GLuint initTextureID, float mass, float thrust) : GameObject2D(initPosition,
initOrientaion, initSize, initTextureID)
{
	this-> mass = mass;

	velocity = glm::vec2(0.0f, 0.0f);
}

float Counter = 0;

void Player::update(double tDelta)
{
	GLuint bulletTexture = loadTexture("Resources\\Textures\\bullet.png");

	
	float bulletDelay = 1.0f;

	float rotationSpeed = glm::radians(90.0f);

	GameObject2D* player = getObject("player");

	float directionX = cos(player->orientation);

	float directionY = sin(player->orientation);


	float invMass = 1.0f / mass;

	glm::vec2 F = glm::vec2(0.0f, 0.0f);


	if (keys.test(Key::W) == true)
	{
		F.x += directionX * thrust;
		F.y += directionY * thrust;

	}

	if (keys.test(Key::S) == true)
	{
		F.x += directionX * -thrust;
		F.y += directionY * -thrust;
	}

	if (keys.test(Key::A) == true)
	{
		player->orientation += rotationSpeed * (float)tDelta;
	}
		
		if (keys.test(Key::D) == true)
	{
		player->orientation -= rotationSpeed * (float)tDelta;
	}

		Counter += (float)tDelta;

	if (keys.test(Key::SPACE) == true)
	{

		while (Counter >= 0.4)
		{
			Bullet* bullet = new Bullet(glm::vec2(position.x, position.y), orientation, glm::vec2(0.5f, 0.5f), bulletTexture, 1.0f, 1.0f);

			Counter -= 0.4f;
			addObject("Bullet", bullet);
		}
	}
    
	//impulse forces / game borders
	 
	//south
	if (position.y < -getViewplaneHeight() / 2.0f)
	{
		position.y = getViewplaneHeight() / 2.0f - 0.01;
	}
	//north
	if (position.y > getViewplaneHeight() / 2.0f)
	{
		position.y = -getViewplaneHeight() / 2.0f - 0.01;
	}
	//west
	if (position.x < -getViewplaneWidth() / 2.0f)
	{
		position.x = getViewplaneWidth() / 2.0f - 0.01;
	}
	//east
	if (position.x > getViewplaneWidth() / 2.0f)
	{
		position.x = -getViewplaneWidth() / 2.0f - 0.01;
	}

	//acceleration
	glm::vec2 a = F * (invMass);

	//velocity
	velocity = velocity + (a * (float)tDelta);

	//position
	position = position + (velocity * (float)tDelta);
}