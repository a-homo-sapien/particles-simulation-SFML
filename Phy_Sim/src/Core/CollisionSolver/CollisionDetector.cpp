#include "CollisionDetector.h"

Core::CollisionDetector::CollisionDetector(sf::Vector2u border, std::vector<Verlet>* objects)
	: border{border}, verletObjects{objects}
{
	assert(this->border.x > 10 && this->border.y > 10);
	assert(verletObjects != nullptr);
}

void Core::CollisionDetector::clampObjectsToBorder()
{
	for (auto& obj : *verletObjects)
	{
		sf::Vector2f borderf = sf::Vector2f{ border };

		float edgePos{};
		//
		// left
		edgePos = obj.currentPosition.x - obj.radius;
		if (edgePos < 0.f)
		{
			obj.currentPosition.x -= edgePos;
		}
		// right
		edgePos = obj.currentPosition.x + obj.radius;
		if (edgePos > borderf.x)
		{
			obj.currentPosition.x -= (edgePos - borderf.x);
		}
		//
		// up
		edgePos = obj.currentPosition.y - obj.radius;
		if (edgePos < 0.f)
		{
			obj.currentPosition.y -= edgePos;
		}
		// down
		edgePos = obj.currentPosition.y + obj.radius;
		if (edgePos > borderf.y)
		{
			obj.currentPosition.y -= (edgePos - borderf.y);
		}
	}
}


