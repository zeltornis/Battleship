#pragma once
#include "Actor.hpp"
#include "RandomEngine.hpp"

#define TEST_RUN

#ifdef TEST_RUN
#include <iostream>
#endif // TEST_RUN


class Bot :
    public Actor
{
public:
    Bot(RandomEngine& rng)
        : Actor(), rng(rng)
    {}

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
            remainingShipCells += size;
        }
    }

    Grid::ShotResult TakeTurn() override;

private:
    RandomEngine& rng;
    bool shipFound{ false };
    Vector2Int lastShipHitCoord{ -1, -1 };
    bool shipDirectionFound{ false };
    Vector2Int shipFollowupDirection{ 0, 0 };

    Vector2Int GetRandomTarget() const;

    Vector2Int GetFollowupTarget();
};

