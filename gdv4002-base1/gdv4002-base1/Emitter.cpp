//#include "Emitter.h"
//#include "Engine.h"
//#include "Bullet.h"
//
//using namespace std;
//
//Emitter::Emitter(glm::vec2 initPosition, glm::vec2 initSize, float 
//	emitTimeInterval) : GameObject2D(initPosition, 0.0f, initSize, 0)
//{
//	this->emitTimeInterval = emitTimeInterval;
//	emitCounter = emitTimeInterval;
//
//	particleNumber = 0;
//
//	for (int i = 0; i < 8; i++)
//	{
//
//		string path = "Resources\\Textures\\Snow\\snowflake" + to_string(i + 1) + string(".png");
//		snowflakes[i] = loadTexture(path.c_str());
//
//		if (snowflakes[i] > 0)
//			cout << "succesfully loaded texture " << path << endl;
//		else
//			cout << "failed to load texture " << path << endl;
//	}
//
//
//}
//
//void Emitter::render() 
//{
//}
//
//void Emitter::update(double tDelta)
//{
//
//	emitCounter += (float)tDelta;
//
//	while (emitCounter >= emitTimeInterval)
//	{
//		emitCounter -= emitTimeInterval;
//
//		Snowflake* s1 = new Snowflake(glm::vec2(x, y), 0.0f, glm::vec2(scale, scale), snowflakes[spriteIndex], mass, rotationSpeed);
//
//		string key = string("snowflake");
//
//		if (particleNumber > 0)
//		{
//			key += to_string(particleNumber);
//		}
//
//		particleNumber++;
//
//		addObject(key.c_str(), s1);
//	}
//}

