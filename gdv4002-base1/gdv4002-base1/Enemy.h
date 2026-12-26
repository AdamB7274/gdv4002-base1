#pragma once
#include "GameObject2D.h"
#include <glm\glm.hpp>
#include <random>

class Enemy : public GameObject2D
{
private:

	float mass;
	float rotation; // in radians
	glm::vec2 velocity;

	std::mt19937 gen;

	std::uniform_real_distribution<float> randomY, randomX;

public:
	Enemy(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, float initialRotation, float initialVelocity, float mass);

	void update(double tDelta) override;

};
