#pragma once
#include"../Verlet/Verlet.h"
#include<vector>
#include<cassert>
namespace Core {
	class CollisionDetector
	{
	public:
		CollisionDetector(sf::Vector2u border, std::vector<Verlet>* objects);

		// methods
		void clampObjectsToBorder();
		virtual void detectCollisions() = 0;

		// member variables
	protected:
		sf::Vector2u border{};
		std::vector<Verlet> * verletObjects{};
	};
}

