#include "PhysicsSolver.h"


Core::PhysicsSolver::PhysicsSolver(size_t numberOfObjects, sf::Vector2u border, Algorithm::BASIC)
	: numberOfObjects{ numberOfObjects },
	verletObjects{numberOfObjects}
	
{
	assert(numberOfObjects > 0);
	assert(verletObjects.data() != nullptr);
	collDetect = new BasicAlgorithm(border, &verletObjects);
	//collDetect = new BasicAlgorithm( border , &verletObjects);
	//collDetect = new GridAlgorithm<20, 30>(border, &verletObjects, {64.f, 54.f});
	
	verletObjects.clear();
}
//template<size_t Y, size_t X>
//Core::PhysicsSolver::PhysicsSolver(size_t numberOfObjects, sf::Vector2u border, Algorithm::GRID<Y, X>)
//	: numberOfObjects{ numberOfObjects },
//	verletObjects{ numberOfObjects }
//	
//{
//	assert(numberOfObjects > 0);
//	assert(verletObjects.data() != nullptr);
//	collDetect = new GridAlgorithm<Y, X>(border, &verletObjects, { 1920.f / float(Y), 1080.f / float(X)});
//	//collDetect = new BasicAlgorithm(border, &verletObjects);
//	//collDetect = new GridAlgorithm<20, 30>(border, &verletObjects, {64.f, 54.f});
//	
//	verletObjects.clear();
//}

void Core::PhysicsSolver::addObject(const Verlet& obj)
{
	verletObjects.push_back(obj);
}

void Core::PhysicsSolver::update(float dt, int step)
{
	if (verletObjects.size() < 1) return;
	const float step_dt = dt / float(step);
	for(int i{}; i < step; i++)
	{
		collDetect->clampObjectsToBorder();
		collDetect->detectCollisions();

		for (auto& obj : verletObjects)
		{
			obj.accelorate(gravity);
			obj.update(step_dt);
		}
	}
}

void Core::PhysicsSolver::addPointForce(sf::Vector2f point, float magnitute)
{
	for (auto& obj : verletObjects)
	{
		const sf::Vector2f distanceVec = point - obj.currentPosition;
		const float length = distanceVec.length();
		obj.accelorate(magnitute * 600.f * ((64.f) / (obj.radius)) * distanceVec / (length * length));
	}
}

void Core::PhysicsSolver::forEach(std::function<void(const Verlet&)> function)
{
	for (const auto& obj : verletObjects)
	{
		function(obj);
	}
}

size_t Core::PhysicsSolver::objectCount()
{
	return numberOfObjects;
}

