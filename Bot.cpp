#include "Bot.hpp"

Grid::ShotResult Bot::TakeTurn()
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

Vector2Int Bot::GetRandomTarget() const
{
    auto target = targetGrid.GetRandomCellCoord(rng);
    while (!targetGrid.CanShootCell(target))
    {
        target = targetGrid.GetRandomCellCoord(rng);
    }
    return target;
}

Vector2Int Bot::GetFollowupTarget()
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
