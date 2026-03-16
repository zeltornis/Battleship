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

	Grid::ShotResult ReceiveShot(const Vector2Int coord) 
	{ 
		return myGrid.GetResult(coord);
	};
protected:
	Grid myGrid;
	Grid targetGrid;
	Actor* opponentPtr = nullptr;
};

