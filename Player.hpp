#pragma once
#include "Actor.hpp"

class Player :
    public Actor
{
public:
    Player(Vector2 origin, int pixelsBetweenGrids)
        : Actor()
    {
        myGrid.SetOrigin(origin);
        int offset = Grid::CalculateOffset(pixelsBetweenGrids);
        targetGrid.SetOrigin(Vector2{ origin.x + offset, origin.y });
        shipSizeIndex = 0;
        isShipToPlaceVertical = false;
    };

    //TODO: refactor using std::span
    template <std::size_t N>
    bool UpdateShipPlacement(const std::array<int, N>& shipSizes)
    {
        Vector2 mousePosition = GetMousePosition();
        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
            isShipToPlaceVertical = !isShipToPlaceVertical;

        //TODO: separate logic from drawing
        int shipSize = shipSizes[shipSizeIndex];
        myGrid.ShowShipToPlace(mousePosition, shipSize, isShipToPlaceVertical);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            if (!myGrid.PlaceShip(mousePosition, shipSize, isShipToPlaceVertical))
                return false;
            shipSizeIndex++;
            remainingShipCells += shipSize;
            if (shipSizeIndex == shipSizes.size())
                return true;
        }
        return false;
    }

    Grid::ShotResult TakeTurn() override
    {
        Vector2 mousePosition = GetMousePosition();
        //TODO: separate logic from drawing
        targetGrid.HighlightTargetCell(mousePosition);
        auto targetCell = targetGrid.GetCellCoord(mousePosition);
        if (targetCell &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            targetGrid.CanShootCell(*targetCell))
        {
            auto result = opponentPtr->ReceiveShot(*targetCell);
            targetGrid.ApplyShot(*targetCell, result);
            return result;
        }
        return Grid::NoResult;
    }

    void Draw() const
    {
        myGrid.Draw();
        targetGrid.Draw();
    };
private:
    int shipSizeIndex;
    bool isShipToPlaceVertical;
};

