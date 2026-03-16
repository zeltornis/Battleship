#pragma once

struct Vector2Int
{
    int x;
    int y;

    Vector2Int operator+(const Vector2Int& other) const
    {
        return Vector2Int{ x + other.x, y + other.y };
    }

    Vector2Int operator-(const Vector2Int& other) const
    {
        return Vector2Int{ x - other.x, y - other.y };
    }

    Vector2Int operator-() const
    {
        return Vector2Int{ -x, -y };
    }

    bool operator==(const Vector2Int other) const
    {
        return x == other.x && y == other.y;
    }

    static const Vector2Int Right;
    static const Vector2Int Left;
    static const Vector2Int Up;
    static const Vector2Int Down;

    static const Vector2Int UpRight;
    static const Vector2Int UpLeft;
    static const Vector2Int DownRight;
    static const Vector2Int DownLeft;

    static const std::array<Vector2Int, 4> Cardinals;
    static const std::array<Vector2Int, 8> AllDirections;
};

inline constexpr Vector2Int Vector2Int::Right{ 1, 0 };
inline constexpr Vector2Int Vector2Int::Left{ -1, 0 };
inline constexpr Vector2Int Vector2Int::Up{ 0, -1 };
inline constexpr Vector2Int Vector2Int::Down{ 0, 1 };

inline constexpr Vector2Int Vector2Int::UpRight{ 1, -1 };
inline constexpr Vector2Int Vector2Int::UpLeft{ -1, -1 };
inline constexpr Vector2Int Vector2Int::DownRight{ 1, 1 };
inline constexpr Vector2Int Vector2Int::DownLeft{ -1, 1 };

inline constexpr std::array<Vector2Int, 4> Vector2Int::Cardinals{ Right, Left, Up, Down };
inline constexpr std::array<Vector2Int, 8> Vector2Int::AllDirections{ 
    Right, Left, Up, Down,
    UpRight, UpLeft, DownRight, DownLeft
};