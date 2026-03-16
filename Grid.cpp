#include "Grid.hpp"
#include "raymath.h"
#include <stack>
#include <unordered_set>

void Grid::ShowShipToPlace(Vector2 mousePosition, int shipSize, bool isVertical)
{
	if (!CanPlaceShip(mousePosition, shipSize, isVertical))
		return;
	// Clear last frame's ship to place:
	for (auto& cell : cells)
	{
		if (cell.GetState() == Cell::State::ShipPlacement)
			cell.ChangeState(Cell::State::Default);
	}

	auto cellCoord = GetCellCoord(mousePosition);
	ChangeStateForShip(cellCoord.value(), shipSize, isVertical, Cell::State::ShipPlacement);
}

void Grid::HighlightTargetCell(Vector2 mousePosition)
{
	// Clear last frame's highlights:
	if (lastHighlightedIndex)
		cells.at(*lastHighlightedIndex).SetHighlight(false);

	auto cellCoord = GetCellCoord(mousePosition);
	if (!cellCoord)
		return;
	int cellIndex = CoordsTo1DIndex(*cellCoord);
	cells.at(cellIndex).SetHighlight(true);
	lastHighlightedIndex = cellIndex;
}

bool Grid::PlaceShip(Vector2 mousePosition, int shipSize, bool isVertical)
{
	auto cellCoord = GetCellCoord(mousePosition);
	if (!cellCoord)
		return false;
	return PlaceShip(*cellCoord, shipSize, isVertical);
}

bool Grid::PlaceShip(Vector2Int cellCoord, int shipSize, bool isVertical)
{
	if (!CanPlaceShip(cellCoord, shipSize, isVertical))
		return false;
	ChangeStateForShip(cellCoord, shipSize, isVertical, Cell::State::Ship);
	return true;
}

void Grid::ApplyShot(Vector2Int cellCoord, Grid::ShotResult result)
{
	assert(result != Grid::NoResult);
	int index = CoordsTo1DIndex(cellCoord);
	switch (result) {
	case Grid::Missed:
		cells.at(index).ChangeState(Cell::State::Empty);
		break;
	case Grid::Hit:
		cells.at(index).ChangeState(Cell::State::ShipHit);
		break;
	case Grid::HitAndSunk:
	case Grid::SunkLastShip:
		MarkShipSunk(cells.at(index));
		break;
	}
}

Grid::ShotResult Grid::FloodFillShip(Cell& target)
{
	// Mark this cell as hit
	target.ChangeState(Cell::State::ShipHit);

	// Flood-fill to see if any connected Ship cells remain
	std::stack<Cell*> toProcess;
	std::unordered_set<Cell*> visited;
	toProcess.push(&target);
	visited.insert(&target);

	while (!toProcess.empty()) {
		Cell* current = toProcess.top();
		toProcess.pop();

		// Only loop through N, W, S, E
		for (int dir = 0; dir < (int)NeighborDirection::Length; dir+=2) {
			Cell* neighbor = GetNeighborMut(*current, (NeighborDirection)dir);
			if (!neighbor) continue;

			if (neighbor->GetState() == Cell::State::Ship) {
				// Found another intact part of the ship
				return ShotResult::Hit;
			}
			if (neighbor->GetState() == Cell::State::ShipHit &&
				visited.find(neighbor) == visited.end()) {
				// Keep exploring connected hit cells
				toProcess.push(neighbor);
				visited.insert(neighbor);
			}
		}
	}

	// No intact Ship cells found -> the whole ship is sunk
	/*for (const auto& cell : visited)
	{
		cell->ChangeState(Cell::State::ShipSunk);
	}*/
	MarkShipSunk(target);

	return ShotResult::HitAndSunk;
}

Grid::ShotResult Grid::GetResult(Vector2Int cellCoord)
{
	auto& target = cells.at(CoordsTo1DIndex(cellCoord));

	switch (target.GetState()) {
	case Cell::State::Default:
		target.ChangeState(Cell::State::Empty);
		return Grid::Missed;

	case Cell::State::Empty:
	case Cell::State::ShipHit:
	case Cell::State::ShipSunk:
		// Cannot target cells that have been shot before
		return Grid::NoResult;

	case Cell::State::Ship:
		// Check if ship is sunk and return Hit or HitAndSunk
		return FloodFillShip(target);

	default:
		return Grid::Missed;
	}
}

Vector2Int Grid::GetRandomCellCoord(const RandomEngine& rng) const
{
	return Vector2Int{ rng.GetRandInt(0, dimension - 1), rng.GetRandInt(0, dimension - 1) };
}

bool Grid::CanPlaceShip(Vector2 mousePosition, int shipSize, bool isVertical) const
{
	auto cellCoord = GetCellCoord(mousePosition);
	if (!cellCoord)
		return false;
	return CanPlaceShip(*cellCoord, shipSize, isVertical);
}

bool Grid::CanPlaceShip(Vector2Int cellCoord, int shipSize, bool isVertical) const
{
	int col = cellCoord.x;
	int row = cellCoord.y;
	if (isVertical && (row + shipSize > dimension) ||
		!isVertical && (col + shipSize > dimension))
		return false;
	for (int i = 0; i < shipSize; i++)
	{
		if (isVertical && !IsCellAvailable(cells.at(col * dimension + row + i)))
			return false;
		if (!isVertical && !IsCellAvailable(cells.at((col + i) * dimension + row)))
			return false;
	}
	return true;
}

bool Grid::CanShootCell(Vector2 mousePosition) const
{
	auto coord = GetCellCoord(mousePosition);
	if (!coord)
		return false;
	return CanShootCell(*coord);
}

bool Grid::CanShootCell(Vector2Int cellCoord) const
{
	int index = CoordsTo1DIndex(cellCoord);
	return cells.at(index).GetState() == Cell::State::Default;
}

std::optional<Vector2Int> Grid::GetCellCoord(Vector2 mousePosition) const
{
	if (!PositionInGrid(mousePosition))
		return std::nullopt;
	Vector2 relativePos = Vector2Subtract(mousePosition, origin);
	int col = (int)(relativePos.x / Cell::GetCellSizeWithPadding());
	int row = (int)(relativePos.y / Cell::GetCellSizeWithPadding());
	return Vector2Int{ col, row };
}

bool Grid::PositionInGrid(Vector2 position) const
{
	int gridLength = Cell::GetCellSizeWithPadding() * dimension;
	return position.x >= origin.x
		&& position.y >= origin.y
		&& position.x < origin.x + gridLength
		&& position.y < origin.y + gridLength;
}

bool Grid::CellCoordInGrid(Vector2Int cellCoord) const
{
	return cellCoord.x >= 0
		&& cellCoord.y >= 0
		&& cellCoord.x < dimension
		&& cellCoord.y < dimension;
}

bool Grid::IsCellAvailable(const Cell& cell) const
{
	if (cell.GetState() == Cell::State::Ship)
		return false;
	// Check neighbors:
	for (int dir = 0; dir < (int)NeighborDirection::Length; dir++)
	{
		const auto neighbor = GetNeighbor(cell, (NeighborDirection)dir);
		if (neighbor && neighbor->GetState() == Cell::State::Ship)
			return false;
	}
	return true;
}

void Grid::ChangeStateForShip(Vector2Int firstCellCoord, int shipSize, bool isVertical, Cell::State newState)
{
	int col = firstCellCoord.x;
	int row = firstCellCoord.y;
	for (int i = 0; i < shipSize; i++)
	{
		if (isVertical)
			cells.at(col * dimension + row + i).ChangeState(newState);
		else
			cells.at((col + i) * dimension + row).ChangeState(newState);
	}
}

void Grid::MarkShipSunk(Cell& startingCell)
{
	assert(startingCell.GetState() != Cell::State::ShipSunk);
	assert(startingCell.GetState() != Cell::State::Ship);
	startingCell.ChangeState(Cell::State::ShipSunk);
	for (int dir = 0; dir < (int)NeighborDirection::Length; dir++)
	{
		auto neighbor = GetNeighborMut(startingCell, (NeighborDirection)dir);
		if (!neighbor)
			continue;
		switch (neighbor->GetState()) {
		case Cell::State::ShipHit:
			MarkShipSunk(*neighbor);
			break;
		case Cell::State::Default:
			neighbor->ChangeState(Cell::State::Empty);
			break;
		}
	}
}

const Cell* Grid::GetNeighbor(const Cell& cell, NeighborDirection direction) const
{
	Vector2Int neighbor = { cell.GetCol(), cell.GetRow() };
	switch (direction)
	{
	case NeighborDirection::N:
		neighbor.y -= 1;
		break;
	case NeighborDirection::NE:
		neighbor.x += 1; neighbor.y -= 1;
		break;
	case NeighborDirection::E:
		neighbor.x += 1;
		break;
	case NeighborDirection::SE:
		neighbor.x += 1; neighbor.y += 1;
		break;
	case NeighborDirection::S:
		neighbor.y += 1;
		break;
	case NeighborDirection::SW:
		neighbor.x -= 1; neighbor.y += 1;
		break;
	case NeighborDirection::W:
		neighbor.x -= 1;
		break;
	case NeighborDirection::NW:
		neighbor.x -= 1; neighbor.y -= 1;
		break;
	}

	if (CellCoordInGrid(neighbor))
		return &cells.at(CoordsTo1DIndex(neighbor));
	return nullptr; // neighbor outside grid
}

Cell* Grid::GetNeighborMut(Cell& cell, NeighborDirection direction)
{
	Vector2Int neighbor = { cell.GetCol(), cell.GetRow() };
	switch (direction)
	{
	case NeighborDirection::N:
		neighbor.y -= 1;
		break;
	case NeighborDirection::NE:
		neighbor.x += 1; neighbor.y -= 1;
		break;
	case NeighborDirection::E:
		neighbor.x += 1;
		break;
	case NeighborDirection::SE:
		neighbor.x += 1; neighbor.y += 1;
		break;
	case NeighborDirection::S:
		neighbor.y += 1;
		break;
	case NeighborDirection::SW:
		neighbor.x -= 1; neighbor.y += 1;
		break;
	case NeighborDirection::W:
		neighbor.x -= 1;
		break;
	case NeighborDirection::NW:
		neighbor.x -= 1; neighbor.y -= 1;
		break;
	}

	if (CellCoordInGrid(neighbor))
		return &cells.at(CoordsTo1DIndex(neighbor));
	return nullptr; // neighbor outside grid
}


int Grid::CoordsTo1DIndex(Vector2Int coords)
{
	return coords.x * dimension + coords.y;
}

int Grid::CoordsTo1DIndex(int col, int row)
{
	return col * dimension + row;
}

