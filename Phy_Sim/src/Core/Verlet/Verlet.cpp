#include "Verlet.h"

Core::Verlet::Verlet(sf::Vector2f pos, sf::Vector2f acc, float r, sf::Color col)
	: currentPosition{ pos }, oldPosition{ pos }, acceloration{acc}, radius{ r }, color{ col }
{}

void Core::Verlet::accelorate(sf::Vector2f acc)
{
	acceloration += acc;
}

void Core::Verlet::update(float dt)
{
	const sf::Vector2 newPos = 2.0f * currentPosition - oldPosition + (dt * dt) * acceloration;
	oldPosition = currentPosition;
	currentPosition = newPos;
	acceloration = {};
}
