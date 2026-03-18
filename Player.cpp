#include "Player.hpp"

Player::Player(Vector2 origin, int pixelsBetweenGrids)
    : Actor()
{
    myGrid.SetOrigin(origin);
    int offset = Grid::CalculateOffset(pixelsBetweenGrids);
    targetGrid.SetOrigin(Vector2{ origin.x + offset, origin.y });
    shipSizeIndex = 0;
    isShipToPlaceVertical = false;
}

Grid::ShotResult Player::TakeTurn()
{
    Vector2 mousePosition = GetMousePosition();
    //TODO: separate logic from drawing
    auto targetCell = targetGrid.GetCellCoord(mousePosition);
    if (!targetCell)
        return Grid::NoResult;
    targetGrid.HighlightTargetCell(*targetCell);
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        targetGrid.CanShootCell(*targetCell))
    {
        auto result = opponentPtr->ReceiveShot(*targetCell);
        targetGrid.ApplyShot(*targetCell, result);
        targetGrid.ClearHighlight();
        return result;
    }
    return Grid::NoResult;
}

void Player::Draw() const
{
    myGrid.Draw();
    targetGrid.Draw();
}
