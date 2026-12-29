#include "Bullet.h"
#include "Engine.h"

extern glm::vec2 gravity;

Bullet::Bullet(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTexture, float mass, float thrust)
	: GameObject2D(initPosition, initOrientation, initSize, initTexture)
{

	float directionX = cos(orientation);

	float directionY = sin(orientation);

	this->mass = mass;
	
	velocity = glm::vec2(directionX, directionY);
}

void Bullet::update(double tDelta)
{
	//movement
	
	//sum forces
	glm::vec2 F = gravity;

	//acceleration
	glm::vec2 accel = F * (1.0f / mass);

	//velocity
	velocity = velocity + accel * (float)tDelta;

	//position
	position = position + velocity * (float)tDelta;

	

}