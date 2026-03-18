#pragma once
#include "raylib.h"

class Cell
{
private:
	inline static constexpr int kCellSize = 30;
	inline static constexpr int kPadding = 2;

	int col = 0;
	int row = 0;

	inline static constexpr Color kDefaultColor = RAYWHITE;
	inline static constexpr Color kEmptyColor = { 0, 101, 196, 255 };//{ 0, 121, 202, 255 };
	inline static constexpr Color kShipColor = BLACK;
	inline static constexpr Color kShipPlacementColor = YELLOW;
	inline static constexpr Color kShipPlacementInvalidColor = { 210, 210, 190, 100 };
	inline static constexpr Color kShipHitColor = { 185, 31, 20, 255 };
	inline static constexpr Color kShipSunkColor = { 76, 63, 47, 180 };
	inline static constexpr Color kHighlightColor = BLACK;

	Color currentColor{ kDefaultColor };
	Color lastColor{ kDefaultColor };
public:
	Cell() = default;
	Cell(int col, int row)
		: col(col), row(row)
	{}

	void Draw(const Vector2 origin) const
	{
		float x = origin.x + GetNCellsSize(col);
		float y = origin.y + GetNCellsSize(row);
		Rectangle rec = Rectangle{ x, y, kCellSize, kCellSize };
		if (state == ShipPlacementInvalid)
			DrawRectangleRec(rec, lastColor);
		DrawRectangleRec(rec, currentColor);
		if (isHighlighted)
		{
			DrawRectangleLinesEx(rec, kPadding, kHighlightColor);
		}
	}

	enum State {
		Default,
		Empty,
		Ship,
		ShipPlacement,
		ShipPlacementInvalid,
		ShipHit,
		ShipSunk
	};

	State GetState() const
	{
		return state;
	}

	int GetCol() const
	{
		return col;
	}

	int GetRow() const
	{
		return row;
	}

	void ChangeState(State newState) {
		lastState = state;
		state = newState;
		switch (state) {
		case State::Default:
			currentColor = kDefaultColor;
			break;
		case State::Empty:
			currentColor = kEmptyColor;
			break;
		case State::Ship:
			currentColor = kShipColor;
			break;
		case State::ShipPlacement:
			currentColor = kShipPlacementColor;
			break;
		case State::ShipPlacementInvalid:
			lastColor = currentColor;
			currentColor = kShipPlacementInvalidColor;
			break;
		case State::ShipHit:
			currentColor = kShipHitColor;
			break;
		case State::ShipSunk:
			currentColor = kShipSunkColor;
			break;
		}
	}

	void RevertState()
	{
		ChangeState(lastState);
	}

	void SetHighlight(bool value)
	{
		isHighlighted = value;
	}

	bool IsHighlighted() const
	{
		return isHighlighted;
	}

	static int GetNCellsSize(int n)
	{
		return kPadding + n * (kCellSize + kPadding);
	}

	static int GetCellSizeWithPadding()
	{
		return kCellSize + kPadding;
	}
private:
	State state = State::Default;
	State lastState = State::Default;
	bool isHighlighted = false;
};

