#pragma once
#include "../CollisionDetector.h"
#include "Grid/Grid.h"
#include<thread>
#include<chrono>
#include<iostream>
namespace Core {

    template<size_t Y, size_t X>
    class GridAlgorithm :
        public CollisionDetector
    {
    public:
        GridAlgorithm(sf::Vector2u border, std::vector<Verlet>* const objects, sf::Vector2f cellRectSize) 
            : CollisionDetector{ border, objects }, grid{ cellRectSize } {};
    private:
        void clearGrid()
        {
            for (auto& arry : *grid.grid)
            {
                for (auto& cell : arry)
                {
                    cell.clear();
                }
            }
        };
        
        void addToGrid()
        {
            for (int i{}; i < verletObjects->size(); i++)
            {
                grid.add((*verletObjects)[i].currentPosition, i);
            }
        };

        void solveCollisionIndexIndex(size_t index1, size_t index2)
        {
            const int i = index1;
            const int j = index2;

            auto& obj1 = (*verletObjects)[i];
            auto& obj2 = (*verletObjects)[j];
            const sf::Vector2f distanceVec = obj2.currentPosition - obj1.currentPosition;
            const float distance = distanceVec.length();
            if (distance < (obj1.radius + obj2.radius))
            {
                //const sf::Vector2f normal = distanceVec / powf(distance, 1.2f);
                const sf::Vector2f normal = distanceVec / (distance < 4.f ? 4.f : distance);
                const float delta = (obj1.radius + obj2.radius) - distance;
                const float r12 = obj1.radius * obj1.radius;
                const float r22 = obj2.radius * obj2.radius;
                const float invSumSqu = 1.f / (r12 + r22);

                //obj1.currentPosition -= (delta * 0.5f) * r22 * invSumSqu * normal;
                //obj2.currentPosition += (delta * 0.5f) * r12 * invSumSqu * normal;

                obj1.currentPosition -= (delta * 8.f  * invSumSqu) * normal;
                obj2.currentPosition += (delta * 8.f  * invSumSqu) * normal;
            }
        };
        void solveCollisionCellCell(sf::Vector2u cell1, sf::Vector2u cell2)
        {
            const auto& c1 = (*grid.grid)[cell1.y][cell1.x];
            const auto& c2 = (*grid.grid)[cell2.y][cell2.x];

            for (int i{}; i < c1.size; i++)
            {
                for (int j{}; j < c2.size; j++)
                {
                    solveCollisionIndexIndex(c1.indices[i], c2.indices[j]);
                }
            }
        };

        void detectCollisionItSelf()
        {
           
            for (uint32_t y{}; y < Y; y++)
            {
                for (uint32_t x{}; x < X; x++)
                {
                    solveCollisionCellCell({ x, y }, { x , y });
                }
            }
            
        }
        void detectCollisionX()
        {
            for (uint32_t y{}; y < Y; y++)
            {
                for (uint32_t x{}; x < X - 1; x++)
                {
                    solveCollisionCellCell({ x, y }, { x + 1, y});
                }
            }
        };
        void detectCollisionY()
        {
            for (uint32_t y{}; y < Y - 1; y++)
            {
                for (uint32_t x{}; x < X; x++)
                {
                    solveCollisionCellCell({ x, y }, { x, y + 1 });
                }
            }
        };
        void detectCollisionDiag1()
        {
            for (uint32_t y{}; y < Y - 1; y++)
            {
                for (uint32_t x{}; x < X - 1; x++)
                {
                    solveCollisionCellCell({ x, y }, { x + 1, y + 1 });
                }
            }
        };
        void detectCollisionDiag2()
        {
            for (uint32_t y{}; y < Y - 1; y++)
            {
                for (uint32_t x{1}; x < X; x++)
                {
                    solveCollisionCellCell({ x, y }, { x - 1, y + 1 });
                }
            }
        };

        void detectCollisionEdges()
        {
            const uint32_t sizeY = (*grid.grid).size();
            const uint32_t sizeX = (*grid.grid)[0].size();

            // x
            for (uint32_t x{}; x < sizeX - 1; x++)
            {
                solveCollisionCellCell({ x, 0 }, { x + 1 , 0 });
            }
            for (uint32_t x{}; x < sizeX - 1; x++)
            {
                solveCollisionCellCell({ x, sizeY-1 }, { x + 1 , sizeY-1 });
            }

            // y
            for (uint32_t y{}; y < sizeY - 1; y++)
            {
                solveCollisionCellCell({ 0, y }, { 0 , y+1 });
            }
            for (uint32_t y{}; y < sizeY - 1; y++)
            {
                solveCollisionCellCell({ sizeX-1, y }, { sizeX-1 , y + 1 });
            }
            /*for (uint32_t y{}; y < (*grid.grid).size(); y++)
            {
                const size_t size = (*grid.grid)[y].size();
                for (uint32_t x{}; x < size; x++)
                {
                    solveCollisionCellCell({ x, y }, { x , y });
                }
            }*/
        }

        void detect()
        {
            //static const auto repeat = [&](uint32_t thread, uint32_t n) 
            //    {
            //        static const float frameTime = 1.f / 60.f;
            //        while (true)
            //        {
            //            const auto first = std::chrono::high_resolution_clock::now();
            //            //
            //            for(int i{}; i < n; i++)
            //            {
            //                detectCollisionItSelf(thread);
            //            }
            //            //
            //            const auto seconds = std::chrono::high_resolution_clock::now();
            //            const float delta = std::chrono::duration_cast<std::chrono::milliseconds>(seconds - first).count();
            //            //if(delta < frameTime)
            //            {
            //              // std::this_thread::sleep_for(std::chrono::milliseconds(size_t(frameTime - delta)));
            //               std::this_thread::sleep_for(std::chrono::milliseconds(size_t(frameTime * 1000.f / float(n))));
            //            }
            //        }
            //    };
            //static bool init = false;
            //if (init == false)
            //{
            //    std::cout << "being";
            //    threads.clear();
            //    for (uint32_t i{}; i < threadNum; i++)
            //    {
            //        threads.push_back(std::thread(repeat, i, 3));
            //    }
            //}
            //init = true;
            detectCollisionItSelf();
            detectCollisionX();
            detectCollisionY();
            detectCollisionDiag1();
            detectCollisionDiag2();
            //for (uint32_t y{ 1 }; y < (*grid.grid).size() - 1; y++)
            //{
            //    const size_t size = (*grid.grid)[y].size();
            //    for (uint32_t x{ 1 }; x < size - 1 ; x++)
            //    {
            //        // self
            //        //solveCollisionCellCell({ x, y }, { x , y });

            //        // x
            //        solveCollisionCellCell({ x, y }, { x + 1, y });

            //        // y
            //        solveCollisionCellCell({ x, y }, { x, y + 1 });

            //        // diag 1
            //        solveCollisionCellCell({ x, y }, { x + 1, y + 1 });

            //        // diag 2
            //        solveCollisionCellCell({ x, y }, { x - 1, y + 1 });

            //        //solveCollisionCellCell({ x, y }, { x - 1, y + 1 });
            //    }
            //}

            //detectCollisionEdges();

            //for (uint32_t y{}; y < (*grid.grid).size(); y++)
            //{
            //    const size_t size = (*grid.grid)[y].size();
            //    for (uint32_t x{}; x < size; x++)
            //    {
            //        // self
            //        solveCollisionCellCell({ x, y }, { x , y });
            //    }
            //}
        }
        void detectCollisions() override
        {
          clearGrid();

          addToGrid();
          detect();
          
        };

    private:
        const static int threadNum = 4;
        const static int threadStep = Y / threadNum;
        std::vector<std::thread> threads;
        Grid<Y, X> grid;
    };
}


