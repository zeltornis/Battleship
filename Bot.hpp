#pragma once
#include "Actor.hpp"
#include "RandomEngine.hpp"
#include <iostream>

#define TEST_RUN

class Bot :
    public Actor
{
public:
    Bot(RandomEngine& rng)
        : Actor(), rng(rng)
    {
    };

    //TODO: refactor using std::span
    template <std::size_t N>
    void ShipPlacement(const std::array<int, N>& shipSizes)
    {
        for (auto& size : shipSizes)
        {
            auto randomCoord = myGrid.GetRandomCellCoord(rng);
            bool isVertical = rng.GetRandBool();
#ifdef TEST_RUN
            randomCoord = { 0, 0 };
            isVertical = false;
#endif // TEST_RUN

            while (!myGrid.CanPlaceShip(randomCoord, size, isVertical))
            {
                randomCoord = myGrid.GetRandomCellCoord(rng);
                isVertical = rng.GetRandBool();
            }
#ifdef TEST_RUN
            std::cout << size << ' ' << randomCoord.x << ' ' << randomCoord.y << ' ' << isVertical << '\n';
#endif // TEST_RUN

            myGrid.PlaceShip(randomCoord, size, isVertical);
        }
    }

    Grid::ShotResult TakeTurn() override
    {
        auto target = targetGrid.GetRandomCellCoord(rng);
        while (!targetGrid.CanShootCell(target))
        {
            target = targetGrid.GetRandomCellCoord(rng);
        }
        auto result = opponentPtr->ReceiveShot(target);
        targetGrid.ApplyShot(target, result);
        return result;
    }

private:
    RandomEngine& rng;

};

