#pragma once
#include "Cell.hpp"
#include <array>
#include <optional>
#include "RandomEngine.hpp"
#include "Vector2Int.h"
#include <assert.h>

class Grid
{
private:
	inline static constexpr int dimension = 10;

	std::array<Cell, dimension* dimension> cells;

	Vector2 origin;
	Vector2 center;

public:
	Grid()
	{
		origin = Vector2{ 0, 0 };
		center = Vector2{ 0, 0 };
		for (int i = 0; i < dimension * dimension; i++) 
		{
			cells[i] = Cell{ i / dimension, i % dimension };
		}
	}

	void SetCenter(Vector2 newCenter)
	{
		center = newCenter;
		SetOriginFromCenter();
	}

	void Draw() const;

	enum ShotResult {
		NoResult,
		Missed,
		Hit,
		HitAndSunk,
		SunkLastShip
	};

	void ShowShipToPlace(Vector2 mousePosition, int shipSize, bool isVertical);
	void HighlightTargetCell(Vector2Int cellCoord);
	void ClearHighlight();

	// Deretmines if a ship can be placed at the coordinates
	bool CanPlaceShip(Vector2 mousePosition, int shipSize, bool isVertical) const;
	bool CanPlaceShip(Vector2Int cellCoord, int shipSize, bool isVertical) const;

	// Determines if the cell at coordinates is a valid target
	bool CanShootCell(Vector2 mousePosition) const;
	bool CanShootCell(Vector2Int cellCoord) const;

	bool IsCellEmpty(Vector2Int cellCoord) const;

	// Attempts to place a ship at the coordinates; returns success
	bool PlaceShip(Vector2 mousePosition, int shipSize, bool isVertical);
	bool PlaceShip(Vector2Int cellCoord, int shipSize, bool isVertical);

	// Attempts to place a ship at the current shipToPlace cells; returns success
	bool PlaceShip();

	// Updates the grid applying the result of a shot
	void ApplyShot(Vector2Int cellCoord, ShotResult result);

	ShotResult GetResult(Vector2Int cellCoord);

	Vector2Int GetRandomCellCoord(const RandomEngine& rng) const;

	std::optional<Vector2Int> GetCellCoord(Vector2 mousePosition) const;
	
	bool CellCoordInGrid(Vector2Int cellCoord) const;

private:
	static int CoordsTo1DIndex(Vector2Int coords);
	static int CoordsTo1DIndex(int col, int row);

	void SetOriginFromCenter();

	bool PositionInGrid(Vector2 position) const;
	bool IsCellAvailable(const Cell& cell) const;
	void ChangeStateForShip(Vector2Int firstCellCoord, int shipSize, bool isVertical, Cell::State newState);
	void MarkShipSunk(Cell& startingCell);
	ShotResult Grid::FloodFillShip(Cell& target);

	std::optional<int> lastHighlightedIndex;

	const Cell* GetNeighbor(const Cell& cell, Vector2Int direction) const;
	Cell* GetNeighbor(Cell& cell, Vector2Int direction);
};

