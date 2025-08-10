#include "EventHandler.h"
using namespace sfev;


template<typename T>
inline void CallBack<T>::addCallBack(T ev, EvFunc func)
{
	evMap.insert(std::pair{ev, func});
}

template<typename T>
void sfev::CallBack<T>::useCallBack(T ev)
{
	const auto iter = evMap.find(ev);
	if (iter != evMap.end())
	{
		
		auto f = evMap.at(ev);
		f();
	}
}






EventManager::EventManager(sf::Window* window) : window{ window }
{
}

void sfev::EventManager::addKeyPressed(Key key, std::function<void()> callBack)
{
	keyPressedCB.addCallBack(key, callBack);
}

void sfev::EventManager::addKeyReleased(Key key, std::function<void()> callBack)
{
	keyReleasedCB.addCallBack(key, callBack);
}


void sfev::EventManager::addMousePressed(MouseKey key, std::function<void()> callBack)
{
	mousePressedCB.addCallBack(key, callBack);
}

void sfev::EventManager::addMouseReleased(MouseKey key, std::function<void()> callBack)
{
	mouseReleasedCB.addCallBack(key, callBack);
}

void sfev::EventManager::addEvent(std::function<void(const sf::Event& event) > callBack)
{
	eventsCB.push_back(callBack);
}
void EventManager::update()
{
	while (const std::optional event = window->pollEvent())
	{

		if (event->is<sf::Event::KeyPressed>())
		{
			const auto key = event->getIf<sf::Event::KeyPressed>();
			keyPressedCB.useCallBack(key->code);
		}
		else if (event->is<sf::Event::KeyReleased>())
		{
			const auto key = event->getIf<sf::Event::KeyReleased>();
			keyReleasedCB.useCallBack(key->code);

		}
		else if (event->is<sf::Event::MouseButtonPressed>())
		{
			const auto key = event->getIf<sf::Event::MouseButtonPressed>();
			mousePressedCB.useCallBack(key->button);
		}
		else if (event->is<sf::Event::MouseButtonReleased>())
		{
			const auto key = event->getIf<sf::Event::MouseButtonReleased>();
			mouseReleasedCB.useCallBack(key->button);
		}
		else
		{
			for (auto& CB : eventsCB)
			{
				CB(event.value());
			}
		}
	}
}