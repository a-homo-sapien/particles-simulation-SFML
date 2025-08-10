#pragma once

#include<SFML/Graphics.hpp>

#include<array>
#include<cassert>

namespace Core {
	template<size_t N>
	class Cell
	{
	public:
		Cell() = default;

		// methods
		void clear()
		{
			size = 0u;
		};
		void add(size_t index)
		{
			if (size < N)
			{
				indices[size] = index;
				size++;
			}
		};

		// member variables
		uint8_t size{};
		size_t indices[N]{};
	};


	template<size_t Y, size_t X>
	class Grid
	{
	public:
		static constexpr size_t N = 4;

		Grid(sf::Vector2f cellSize)
			: cellRectSize{ cellSize },
			grid{ new std::array< std::array< Cell<N>, X>, Y> }
		{
			assert(grid != nullptr);
			assert(cellRectSize.x > 0.999f && cellRectSize.y > 0.999f);

			cellXY = { X, Y };
		};

		// methods
		void add(sf::Vector2f pos, size_t index)
		{
			//(*grid)[x][y].add(index);
			static const float invCellRectSizeX = 1.f / cellRectSize.x;
			static const float invCellRectSizeY = 1.f / cellRectSize.y;

			const int cellX = int(pos.x * invCellRectSizeX);
			const int cellY = int(pos.y * invCellRectSizeY);
			(*grid)[cellY][cellX].add(index);
		};

		// member variables
		
	//protected:
		sf::Vector2i cellXY;
		const sf::Vector2f cellRectSize;
		std::array< std::array< Cell<N>, X>, Y>* const grid{};
	};
}