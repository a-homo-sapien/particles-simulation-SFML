#include "GridAlgorithm.h"

//template<size_t Y, size_t X>
//Core::GridAlgorithm<Y, X>::GridAlgorithm(sf::Vector2u border, std::vector<Verlet>* const objects, sf::Vector2f cellRectSize)
//	: CollisionDetector{ border, objects }, grid{ cellRectSize }
//{}

//template<size_t Y, size_t X>
//void Core::GridAlgorithm<Y, X>::clearGrid()
//{
//	for (auto& arry : *grid.grid)
//	{
//		for (auto& cell : arry)
//		{
//			cell.clear();
//		}
//	}
//}

//template<size_t Y, size_t X>
//void Core::GridAlgorithm<Y, X>::addToGrid()
//{
//	for (int i{}; i < verletObjects->size(); i++)
//	{
//		grid.add((*verletObjects)[i].currentPosition, i);
//	}
//}

//template<size_t Y, size_t X>
//void Core::GridAlgorithm<Y, X>::solveCollisionIndexIndex(size_t index1, size_t index2)
//{
//	const int i = index1;
//	const int j = index2;
//
//	auto& obj1 = (*verletObjects)[i];
//	auto& obj2 = (*verletObjects)[j];
//	const sf::Vector2f distanceVec = obj2.currentPosition - obj1.currentPosition;
//	const float distance = distanceVec.length();
//	if (distance < (obj1.radius + obj2.radius) && distance > 5.0f)
//	{
//		//const sf::Vector2f normal = distanceVec / powf(distance, 1.2f);
//		const sf::Vector2f normal = distanceVec / distance;
//		const float delta = (obj1.radius + obj2.radius) - distance;
//		const float r12 = obj1.radius * obj1.radius;
//		const float r22 = obj2.radius * obj2.radius;
//		const float invSumSqu = 1.f / (r12 + r22);
//
//		obj1.currentPosition -= (delta * 0.5f) * r22 * invSumSqu * normal;
//		obj2.currentPosition += (delta * 0.5f) * r12 * invSumSqu * normal;
//	}
//}
//template<size_t Y, size_t X>
//void Core::GridAlgorithm<Y, X>::solveCollisionCellCell(sf::Vector2u cell1, sf::Vector2u cell2)
//{
//	const auto& c1 = (*grid.grid)[cell1.y][cell1.x];
//	const auto& c2 = (*grid.grid)[cell2.y][cell2.x];
//
//	for (int i{}; i < c1.size; i++)
//	{
//		for (int j{}; j < c2.size; j++)
//		{
//			solveCollisionIndexIndex(c1.indices[i], c2.indices[j]);
//		}
//	}
//}
//template<size_t Y, size_t X>
//void Core::GridAlgorithm<Y, X>::detectCollisionX()
//{
//	for (int i{}; i < (*grid.grid).size(); i++)
//	{
//		const int size = (*grid.grid)[i].size();
//		for (int j{}; j < size - 1 ; j++)
//		{
//			solveCollisionCellCell({i, j}, {i, j + 1} );
//		}
//	}
//}
//template<size_t Y, size_t X>
//void Core::GridAlgorithm<Y, X>::detectCollisionY()
//{
//	for (int i{}; i < (*grid.grid).size() - 1; i++)
//	{
//		const int size = (*grid.grid)[i].size();
//		for (int j{}; j < size; j++)
//		{
//			solveCollisionCellCell({ i, j }, { i + 1, j });
//		}
//	}
//}
//template<size_t Y, size_t X>
//void Core::GridAlgorithm<Y, X>::detectCollisionDiag()
//{
//	for (int i{}; i < (*grid.grid).size() - 1; i++)
//	{
//		const int size = (*grid.grid)[i].size();
//		for (int j{}; j < size - 1; j++)
//		{
//			solveCollisionCellCell({ i, j }, { i + 1, j + 1});
//		}
//	}
//}
//template<size_t Y, size_t X>
//void Core::GridAlgorithm<Y, X>::detectCollisions()
//{
//	clearGrid();
//
//	addToGrid();
//
//	detectCollisionX();
//	detectCollisionY();
//	detectCollisionDiag();
//}
