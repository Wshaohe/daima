#pragma once

#include <vector>

struct Point {
    int x{};
    int y{};

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

enum class Direction {
    Stop = 0,
    Left,
    Right,
    Up,
    Down
};

enum class GameState {
    Start = 0,
    Running,
    Paused,
    GameOver,
    Exit
};
