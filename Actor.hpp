#pragma once
#include "Grid.hpp"

class Actor
{
public:
	Actor()
		: myGrid(), targetGrid()
	{
	};

	virtual ~Actor() = default;

	virtual Grid::ShotResult TakeTurn() = 0;

	void SetOpponent(Actor* opponent)
	{
		opponentPtr = opponent;
	}

	Actor& GetOpponent() const
	{
		return *opponentPtr;
	}

	Grid::ShotResult ReceiveShot(const Vector2Int coord) 
	{
		auto result = myGrid.GetResult(coord);
		if (result == Grid::Hit ||
			result == Grid::HitAndSunk)
			remainingShipCells--;
		if (remainingShipCells == 0)
			return Grid::SunkLastShip;
		return result;
	};
protected:
	Grid myGrid;
	Grid targetGrid;
	Actor* opponentPtr = nullptr;
	int remainingShipCells = 0;
};

