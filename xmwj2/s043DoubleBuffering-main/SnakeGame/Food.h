#pragma once

#include "Common.h"

#include <random>
#include <vector>

class Food {
public:
    void Spawn(int width, int height, const std::vector<Point>& snakeBody, std::mt19937& rng);
    void SetPosition(const Point& p);
    const Point& GetPosition() const;

private:
    Point pos_{};
};
