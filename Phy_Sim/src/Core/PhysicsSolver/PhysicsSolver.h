#pragma once
#include"../CollisionSolver/CollisionDetector.h"
#include"../CollisionSolver/BaiscAlgorithm/BasicAlgorithm.h"
#include "../CollisionSolver/GridAlgorithm/GridAlgorithm.h"
#include<vector>
#include<cassert>
#include<functional>

namespace Core {
	class PhysicsSolver
	{
	public:
		struct Algorithm
		{
			struct BASIC {};
			template<size_t Y, size_t X>
			struct GRID{};
		};
	public:
		PhysicsSolver(size_t numberOfObjects, sf::Vector2u border, Algorithm::BASIC);
		template<size_t Y, size_t X>
		PhysicsSolver(size_t numberOfObjects, sf::Vector2u border, Algorithm::GRID<Y, X>)
			: numberOfObjects{ numberOfObjects },
			verletObjects{ numberOfObjects }

		{
			assert(numberOfObjects > 0);
			assert(verletObjects.data() != nullptr);
			collDetect = new GridAlgorithm<Y, X>(border, &verletObjects, { 1920.f / float(X), 1080.f / float(Y) });
			//collDetect = new BasicAlgorithm(border, &verletObjects);
			//collDetect = new GridAlgorithm<20, 30>(border, &verletObjects, {64.f, 54.f});

			verletObjects.clear();
		};
	

	public:
		// methods
		void addObject(const Verlet& obj);
		void update(float dt, int step);
		void addPointForce(sf::Vector2f point, float magnitute);
		void forEach(std::function<void(const Verlet&)> function);
		size_t objectCount();
		// memeber variables
	public:
		sf::Vector2f gravity{0.f, 2.f};
		size_t numberOfObjects{};
		CollisionDetector* collDetect;
		std::vector<Verlet> verletObjects{};
	};
}
