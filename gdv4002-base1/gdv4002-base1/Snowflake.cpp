#include "Snowflake.h"

extern glm::vec2 gravity;

Snowflake::Snowflake(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTexture, float mass,
	float angleChangePerSecond) : GameObject2D(initPosition, initOrientation, initSize, initTexture)
{

	this->mass = mass;
	velocity = glm::vec2(0.0f, 0.0f);

	this->angleChangePerSecond = angleChangePerSecond;
}

void Snowflake::update(double tDelta)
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


	//rotation
	orientation += angleChangePerSecond * (float)tDelta;
}