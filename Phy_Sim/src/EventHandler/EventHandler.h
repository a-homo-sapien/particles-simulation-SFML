#pragma once

#include<SFML/Graphics.hpp>
#include<map>
#include<functional>
#include<iostream>
#include<vector>

#define logErr(txt) std::cout << "error: " << txt; exit(EXIT_FAILURE);

namespace sfev 
{
	using Ev = sf::Event;
	using EvFunc = std::function<void()>;
	using MouseKey = sf::Mouse::Button;
	using Key = sf::Keyboard::Key;
	using keyboardEventCallBack = std::map <Key, std::function<void()>>;


	template<typename T>
	class CallBack
	{
	public:
		CallBack() = default;
		void addCallBack(T ev, EvFunc func);
		void useCallBack(T ev);

	private:
		std::map <T, EvFunc> evMap;
	};

	class EventManager
	{

	public:

		EventManager(sf::Window* window);
		~EventManager() = default;

		// keyboard
		
		void addKeyPressed(Key key,EvFunc callBack);
		void addKeyReleased(Key key, EvFunc callBack);

		// mouse

		void addMousePressed(MouseKey key, EvFunc callBack);
		void addMouseReleased(MouseKey key, EvFunc callBack);

		// events

		void addEvent(std::function<void(const sf::Event& event) > callBack);

		void update();
	private:
		/*struct keyHeldPair
		{
			Key key{};
			bool isHeld{};
		};
		*/

		/*std::pair<Key, bool> keys[sf::Keyboard::KeyCount];
		std::map< const Key, std::function<void()> > keyHeldMap;*/

		// keyboard call back
		CallBack<Key> keyPressedCB;
		CallBack<Key> keyReleasedCB;

		
		// mouse call back
		CallBack<MouseKey> mousePressedCB;
		CallBack<MouseKey> mouseReleasedCB;

		// other
		std::vector < std::function<void(const sf::Event& ev) >> eventsCB;

		sf::Window* window{};
	};
	
}

