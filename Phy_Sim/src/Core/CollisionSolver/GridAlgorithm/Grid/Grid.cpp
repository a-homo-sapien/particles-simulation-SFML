#include "Grid.h"

//////
// Cell
//////
//
//template<size_t N>
//Core::Cell<N>::Cell()
//
//{}

//template<size_t N>
//void Core::Cell<N>::clear()
//{
//	size = 0u;
//}

//template<size_t N>
//void Core::Cell<N>::add(size_t index)
//{
//	if (size < N)
//	{
//		indices[size] = index;
//		size++;
//	}
//}


//////
// Grid
//////


//template<size_t Y, size_t X>
//Core::Grid< Y, X>::Grid(sf::Vector2f cellSize)
//	: cellRectSize{cellSize},
//	grid{new std::array< std::array< Cell<N>, X>, Y> }
//{
//	assert(grid != nullptr);
//	assert(cellRectSize.x > 0.999f && cellRectSize.y > 0.999f);
//
//	cellXY = {X, Y};
//}

//template<size_t Y, size_t X>
//void Core::Grid<Y, X>::add(sf::Vector2f pos, size_t index)
//{
//	//(*grid)[x][y].add(index);
//	const int cellX = int(pos.x / cellRectSize.x);
//	const int cellY = int(pos.y / cellRectSize.y);
//	(*grid)[cellY][cellX].add(index);
//}


