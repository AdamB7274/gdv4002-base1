#include "Enemy.h"
#include "Engine.h"

extern glm::vec2 gravity;

using namespace std;

Enemy::Enemy(
	glm::vec2 initPosition, float initOrientation, glm::vec2 initSize,
	GLuint initTextureID, float initialRotation, 
	float initialVelocity, float mass) : GameObject2D(initPosition, initOrientation, initSize, initTextureID)
{
	rotation = initialRotation;
	this->mass = mass;

	random_device rd;

	gen = mt19937(rd());

	randomY = uniform_real_distribution<float>(-1.0f, 1.0f);
	randomX = uniform_real_distribution<float>(-1.0f, 1.0f);

	velocity = glm::vec2(randomY(gen), randomX(gen));
}

void Enemy::update(double tDelta)
{
	
	float rotationSpeed = glm::radians(0.7f);

	float movement = 0;

	GameObject2D* Enemy = getObject("Enemy");

	orientation += rotationSpeed;

	glm::vec2 F = gravity;

	glm::vec2 accel = F * (1.0f, mass);

	velocity = velocity + accel * (float)tDelta;

	position = position + velocity * (float)tDelta;


	//south
	if (position.y < -getViewplaneHeight() / 2.0f)
	{
		position.y = getViewplaneHeight() / 2.0f;
	}
	//north
	if (position.y > getViewplaneHeight() / 2.0f)
	{
		position.y = -getViewplaneHeight() / 2.0f;
	}
	//west
	if (position.x < -getViewplaneWidth() / 2.0f)
	{
		position.x = getViewplaneWidth() / 2.0f;
	}
	//east
	if (position.x > getViewplaneWidth() / 2.0f)
	{
		position.x = -getViewplaneWidth() / 2.0f;
	}

}