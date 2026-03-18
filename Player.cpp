#include "Player.hpp"

Player::Player(Vector2 myGridCenter, Vector2 targetGridCenter)
    : Actor()
{
    myGrid.SetCenter(myGridCenter);
    targetGrid.SetCenter(targetGridCenter);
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
