#include "BasicAlgorithm.h"


Core::BasicAlgorithm::BasicAlgorithm(sf::Vector2u border, std::vector<Verlet>* const objects)
	: CollisionDetector{border, objects}
{}

void Core::BasicAlgorithm::detectCollisions()
{
	const int size = verletObjects->size();
	for (int i{}; i < size; i++)	
	{
		auto& obj1 = (*verletObjects)[i];

		for (int j{i}; j < size ; j++)
		//for(auto& obj2 : *verletObjects)
		{
			auto& obj2 = (*verletObjects)[j];
			const sf::Vector2f distanceVec = obj2.currentPosition - obj1.currentPosition;
			const float distance = distanceVec.length();
			if (distance < (obj1.radius + obj2.radius) && distance > 5.0f)
			{
				//const sf::Vector2f normal = distanceVec / powf(distance, 1.2f);
				const sf::Vector2f normal = distanceVec / distance;
				const float delta = (obj1.radius + obj2.radius) - distance;
				const float r12 = obj1.radius * obj1.radius;
				const float r22 = obj2.radius * obj2.radius;
				const float invSumSqu = 1.f / (r12 + r22);

				obj1.currentPosition -= (delta * 0.5f) * r22 * invSumSqu * normal;
				obj2.currentPosition += (delta * 0.5f) * r12 * invSumSqu * normal;
			}
		}
	}
}
