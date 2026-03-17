#pragma once
#include "Actor.hpp"

class Player :
    public Actor
{
public:
    Player(Vector2 origin, int pixelsBetweenGrids);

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

    Grid::ShotResult TakeTurn() override;
    void Draw() const;

private:
    int shipSizeIndex;
    bool isShipToPlaceVertical;
};

