
#define NUMBER_OF_PARTICLES 12800

#include<iostream>

// im gui

#include<SFML/Graphics.hpp>
#include"EventHandler/EventHandler.h"
#include"Core/PhysicsSolver/PhysicsSolver.h"
#include<cmath>
#define PI 3.14159265358979323846f

sf::Color mulColor(const sf::Color& col,float a)
{
	return sf::Color{
		uint8_t(float(col.r) * a),
		uint8_t(float(col.g) * a),
		uint8_t(float(col.b) * a)
	};
}
sf::Color lerp(sf::Color c1, sf::Color c2, float a)
{
	return sf::Color{
		uint8_t((1.f - a) * c1.r + a * c2.r),
		uint8_t((1.f - a) * c1.g + a * c2.g),
		uint8_t((1.f - a) * c1.b + a * c2.b)
	};
}
float randf()
{
	return static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
}
sf::Color randColor()
{
	return {
		static_cast<uint8_t>(randf() * 255.f),
		static_cast<uint8_t>(randf() * 255.f),
		static_cast<uint8_t>(randf() * 255.f),
		255u
	};
}
void addObj(Core::PhysicsSolver& solver, sf::Vector2f pos,sf::Vector2f lastpos, sf::Clock clock)
{
	float t = clock.getElapsedTime().asSeconds();

	float r = sin(t);
	float g = sin(t + PI * 2.f / 3.f );
	float b = sin(t + PI * 4.f / 3.f );

	auto v = Core::Verlet{ pos,{}, 4.f, sf::Color{
		uint8_t((r * 127.5f) + 127.5f),
		uint8_t((g * 127.5f) + 127.5f),
		uint8_t((b * 127.5f) + 127.5f)
	}
	};

	v.oldPosition = lastpos;
	solver.addObject(v);
}
//void drawVertexArry(Core::PhysicsSolver& ps, sf::RenderWindow& window, sf::Texture& texture);
int main(int argc, char** argv)
{
	srand(time(NULL));
	using Key = sf::Keyboard::Key;
	uint32_t width{ 1920 }, height{ 1080 };
	sf::RenderWindow window{ sf::VideoMode{sf::Vector2u{width, height}},"test", sf::Style::Default, sf::State::Fullscreen };

	sfev::EventManager events(&window);
	events.addKeyPressed(Key::A, [](){std::cout << "A" << '\n';});
	events.addKeyPressed(Key::Escape, [&window]() {window.close();});
	events.addEvent(
		[&window](const sf::Event& ev) 
		{
			if (ev.is<sf::Event::Closed>())
			{
				window.close();
			}
		}
	);

	// shape
	sf::Texture circle_texture{ "./resources/circle-64.png" };
	sf::Sprite circle{ circle_texture };

	/*sf::RenderStates render_state{ &circle_texture };
	render_state.coordinateType = sf::CoordinateType::Normalized;
	sf::VertexArray v{ sf::PrimitiveType::Triangles, 6 * 2 };*/

	const int num = NUMBER_OF_PARTICLES;
	Core::PhysicsSolver solver{ num, {width, height}, Core::PhysicsSolver::Algorithm::GRID<160, 240>{} };
	/*solver.addObject(Core::Verlet{
		{21.f, 21.f}, {20.f, 20.f}
		});
	solver.addObject(Core::Verlet{
		{81.f, 21.f}, {-20.f, 20.f}
		});*/
	for (size_t i{}; i < num; i++)
	{
		solver.addObject(
			Core::Verlet{
				{randf() * (float)width, randf() * (float)height},
				{0.f, 0.f},
				4.f,
				//(randf() * 32.f) * 0.8f + 10.f,
				
				//randColor()
			}
		);
	}
	sf::RenderStates render_state{ &circle_texture };
	render_state.coordinateType = sf::CoordinateType::Normalized;

	sf::VertexArray va{ sf::PrimitiveType::Triangles, 6 * solver.objectCount() };
	const auto vertexArrayUpdate = [&]()
		{
			size_t i{};
			solver.forEach(
				[&](const Core::Verlet& obj)
				{
					va[6 * i + 0].position = obj.currentPosition + sf::Vector2f{ -obj.radius, -obj.radius };
					va[6 * i + 1].position = obj.currentPosition + sf::Vector2f{ -obj.radius,  obj.radius };
					va[6 * i + 2].position = obj.currentPosition + sf::Vector2f{ obj.radius,  obj.radius };
					va[6 * i + 3].position = obj.currentPosition + sf::Vector2f{ obj.radius,  obj.radius };
					va[6 * i + 4].position = obj.currentPosition + sf::Vector2f{ obj.radius, -obj.radius };
					va[6 * i + 5].position = obj.currentPosition + sf::Vector2f{ -obj.radius, -obj.radius };

					//va[6 * i + 0].texCoords = sf::Vector2f{ 0.f, 0.f };
					//va[6 * i + 1].texCoords = sf::Vector2f{ 0.f, 1.f };
					//va[6 * i + 2].texCoords = sf::Vector2f{ 1.f, 1.f };
					//va[6 * i + 3].texCoords = sf::Vector2f{ 1.f, 1.f };
					//va[6 * i + 4].texCoords = sf::Vector2f{ 1.f, 0.f };
					//va[6 * i + 5].texCoords = sf::Vector2f{ 0.f, 0.f };

					// color
					float a = (obj.currentPosition - obj.oldPosition).length() *0.6f;
					//a = a > 1.f ? 1.f : a;
					//const sf::Color col = mulColor(sf::Color::White, 1.f - a);

					sf::Color col;
					if (a > 1.f)
					{
						a = a > 2.f ? 2.f : a;
						col = lerp(sf::Color::Cyan, sf::Color::Blue, (a - 1.f) * 0.5f);
					}
					else {
						col = lerp(sf::Color::Red, sf::Color::Cyan, a);
					}
					/*va[6 * i + 0].color = obj.color;
					va[6 * i + 1].color = obj.color;
					va[6 * i + 2].color = obj.color;
					va[6 * i + 3].color = obj.color;
					va[6 * i + 4].color = obj.color;
					va[6 * i + 5].color = obj.color;*/

					va[6 * i + 0].color = col;
					va[6 * i + 1].color = col;
					va[6 * i + 2].color = col;
					va[6 * i + 3].color = col;
					va[6 * i + 4].color = col;
					va[6 * i + 5].color = col;

					//window.draw(va, render_state);

					i++;
				}
			);
		};
	const auto vertexArrayInit = [&]()
		{
			//va.resize(6 * ps.objectCount());
			//const sf::Vector2f one{ 0.5f, 0.5f };
			size_t i{};
			solver.forEach(
				[&](const Core::Verlet& obj)
				{
					va[6 * i + 0].position = obj.currentPosition + sf::Vector2f{ -obj.radius, -obj.radius };
					va[6 * i + 1].position = obj.currentPosition + sf::Vector2f{ -obj.radius,  obj.radius };
					va[6 * i + 2].position = obj.currentPosition + sf::Vector2f{ obj.radius,  obj.radius };
					va[6 * i + 3].position = obj.currentPosition + sf::Vector2f{ obj.radius,  obj.radius };
					va[6 * i + 4].position = obj.currentPosition + sf::Vector2f{ obj.radius, -obj.radius };
					va[6 * i + 5].position = obj.currentPosition + sf::Vector2f{ -obj.radius, -obj.radius };

					va[6 * i + 0].texCoords = sf::Vector2f{ 0.f, 0.f };
					va[6 * i + 1].texCoords = sf::Vector2f{ 0.f, 1.f };
					va[6 * i + 2].texCoords = sf::Vector2f{ 1.f, 1.f };
					va[6 * i + 3].texCoords = sf::Vector2f{ 1.f, 1.f };
					va[6 * i + 4].texCoords = sf::Vector2f{ 1.f, 0.f };
					va[6 * i + 5].texCoords = sf::Vector2f{ 0.f, 0.f };

					// color
					va[6 * i + 0].color = obj.color;
					va[6 * i + 1].color = obj.color;
					va[6 * i + 2].color = obj.color;
					va[6 * i + 3].color = obj.color;
					va[6 * i + 4].color = obj.color;
					va[6 * i + 5].color = obj.color;


					//window.draw(va, render_state);

					i++;
				}
			);
		};
	vertexArrayInit();
	std::cout << randf();
	// main loop
	std::cout << solver.objectCount();
	sf::Clock clock;
	clock.start();
	window.setFramerateLimit(60);
	while (window.isOpen()) {
		// verlet
		/*if (solver.verletObjects.size() < num)
		{
			for(int i{}; i < 10 ; i++)
			{
				sf::Vector2f pos{10.f, float(i) * 2.f};
				sf::Vector2f lastpos{5.f, float(i) * 2.f};
				addObj(solver, pos,lastpos ,clock);
			}
		}*/

		// clear
		const auto first = clock.getElapsedTime();
		window.clear({ 30U, 30U, 30U, 255U });
		float boost = 1.f;
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
		{
			boost = 3.f;
		}
		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
		{
			const sf::Vector2i point = sf::Mouse::getPosition(window);
			solver.addPointForce(sf::Vector2f{ (float)point.x, (float)point.y }, 1.f * boost);
		} 
		else if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))
		{
			const sf::Vector2i point = sf::Mouse::getPosition(window);
			solver.addPointForce(sf::Vector2f{ (float)point.x, (float)point.y }, -1.f * boost);
		}
		// handle events
		events.update();
		solver.update(0.10f, 6);


		
		vertexArrayUpdate();
		window.draw(va, render_state);
		
		/*solver.forEach([&](const Core::Verlet& obj)
			{
				circle.setPosition(obj.currentPosition);
				window.draw(circle);
			}
		);*/
		//circle.setColor(sf::Color::Red)
		//circle.setPosition({ 10.f, 50.f });
		//window.draw(circle);
		//// draw
		
		
		// display
		window.display();

		const auto second = clock.getElapsedTime();
		std::cout << "render fps:" << 1.f / (1.e-6 * float((second - first).asMicroseconds())) << '\n';

	} // main loop


	return 0;
}

//void drawVertexArry(Core::PhysicsSolver& ps, sf::RenderWindow& window, sf::Texture& texture)
//{
//	sf::RenderStates render_state{ &texture };
//	render_state.coordinateType = sf::CoordinateType::Normalized;
//
//	sf::VertexArray va{ sf::PrimitiveType::Triangles, 6 * ps.objectCount() };
//	//va.resize(6 * ps.objectCount());
//	const sf::Vector2f one{0.5f, 0.5f};
//	size_t i{};
//	ps.forEach(
//		[&](const Core::Verlet& obj)
//		{
//			va[6 * i + 0].position = obj.currentPosition + sf::Vector2f{ -obj.radius, -obj.radius };
//			va[6 * i + 0].texCoords =					   sf::Vector2f{0.f, 0.f};
//
//			va[6 * i + 1].position = obj.currentPosition + sf::Vector2f{ -obj.radius,  obj.radius };
//			va[6 * i + 1].texCoords =					   sf::Vector2f{ 0.f, 1.f };
//
//			va[6 * i + 2].position = obj.currentPosition + sf::Vector2f{  obj.radius,  obj.radius };
//			va[6 * i + 2].texCoords =					   sf::Vector2f{ 1.f, 1.f };
//
//
//
//
//			va[6 * i + 3].position = obj.currentPosition + sf::Vector2f{  obj.radius,  obj.radius };
//			va[6 * i + 3].texCoords =					   sf::Vector2f{ 1.f, 1.f };
//
//			va[6 * i + 4].position = obj.currentPosition + sf::Vector2f{  obj.radius, -obj.radius };
//			va[6 * i + 4].texCoords =					   sf::Vector2f{ 1.f, 0.f } ;
//
//			va[6 * i + 5].position = obj.currentPosition + sf::Vector2f{ -obj.radius, -obj.radius };
//			va[6 * i + 5].texCoords =					   sf::Vector2f{ 0.f, 0.f };
//
//			// color
//			va[6 * i + 0].color =
//			va[6 * i + 1].color =
//			va[6 * i + 2].color =
//			va[6 * i + 3].color =
//			va[6 * i + 4].color =
//			va[6 * i + 5].color = obj.color;
//
//
//			window.draw(va, render_state);
//			
//			i++;
//		}
//	);
//}