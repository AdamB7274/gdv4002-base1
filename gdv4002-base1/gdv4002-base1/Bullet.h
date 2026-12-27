#pragma once

#include "GameObject2D.h";

class Bullet : public GameObject2D
{

private:

	float mass;
	float thrust = 1.0f;
	glm::vec2 velocity;

public:

	Bullet(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint  initTextureID, float mass, float thrust);

	void update(double tDelta) override;

};