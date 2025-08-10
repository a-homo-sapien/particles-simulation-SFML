#pragma once
#include "../CollisionDetector.h"
#include<iostream>
namespace Core {
    class BasicAlgorithm : public CollisionDetector
    {
    public:
        BasicAlgorithm(sf::Vector2u border, std::vector<Verlet>* const objects);
        void detectCollisions() override;
    };
}

