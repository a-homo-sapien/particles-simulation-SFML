#pragma once
#include<SFML/Graphics.hpp>

namespace Core {
	struct Verlet
	{
		Verlet(
			sf::Vector2f pos = sf::Vector2f{0.f, 0.f},
			sf::Vector2f acc = sf::Vector2f{0.f, 0.f},
			float r = 20.f,
			sf::Color col = sf::Color::White);
		// methods
		void accelorate(sf::Vector2f acc);
		void update(float dt);

		// memeber vaiables
		sf::Vector2f currentPosition{};
		sf::Vector2f oldPosition{};
		sf::Vector2f acceloration{};
		float radius{};
		sf::Color color{};
	};
}
