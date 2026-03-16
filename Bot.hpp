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
            remainingShipCells += size;
        }
    }

    Grid::ShotResult TakeTurn() override
    {
        Vector2Int target;
        if (!shipFound)
            target = GetRandomTarget();
        else
            target = GetFollowupTarget();

        auto result = opponentPtr->ReceiveShot(target);
        if (result == Grid::Hit)
        {
            if (shipFound)
                shipDirectionFound = true;
            lastShipHitCoord = target;
            shipFound = true;
        }
        else if (result == Grid::HitAndSunk)
        {
            shipFound = false;
            shipDirectionFound = false;
        }
        targetGrid.ApplyShot(target, result);
        return result;
    }

private:
    RandomEngine& rng;
    bool shipFound{ false };
    Vector2Int lastShipHitCoord{ -1, -1 };
    bool shipDirectionFound{ false };
    Vector2Int shipFollowupDirection{ 0, 0 };

    Vector2Int GetRandomTarget() const
    {
        auto target = targetGrid.GetRandomCellCoord(rng);
        while (!targetGrid.CanShootCell(target))
        {
            target = targetGrid.GetRandomCellCoord(rng);
        }
        return target;
    }

    Vector2Int GetFollowupTarget()
    {
        Vector2Int target = lastShipHitCoord;
        if (!shipDirectionFound)
        {
            std::vector<Vector2Int> possibleDirs{ 
                Vector2Int::Cardinals.begin(),
                Vector2Int::Cardinals.end() 
            };

            auto dir = rng.ChooseRandom(possibleDirs);
            target = lastShipHitCoord + dir;

            while (!targetGrid.CanShootCell(target)
                && possibleDirs.size() > 1)
            {
                auto it = std::find(possibleDirs.begin(), possibleDirs.end(), dir);
                if (it != possibleDirs.end())
                    possibleDirs.erase(it);

                dir = rng.ChooseRandom(possibleDirs);
                target = lastShipHitCoord + dir;
            }
            shipFollowupDirection = dir;
            assert(targetGrid.CanShootCell(target));
            return target;
        }
        while (!targetGrid.CanShootCell(target))
        {
            if (!targetGrid.CellCoordInGrid(target) ||
                targetGrid.IsCellEmpty(target))
                shipFollowupDirection = -shipFollowupDirection;
            target = target + shipFollowupDirection;
        }
        return target;
    }
};

