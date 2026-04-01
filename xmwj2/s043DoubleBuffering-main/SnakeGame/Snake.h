#pragma once

#include "Common.h"

#include <vector>

class Snake {
public:
    void Reset(int startX, int startY);
    void SetDirection(Direction newDir);
    void Move();
    void Grow();

    bool Occupies(const Point& p, bool includeHead = true) const;
    bool SelfCollision() const;

    const Point& GetHead() const;
    const std::vector<Point>& GetBody() const;
    Direction GetDirection() const;

    void Restore(const std::vector<Point>& body, Direction dir);

private:
    bool IsOpposite(Direction a, Direction b) const;

    std::vector<Point> body_;
    Direction dir_{Direction::Stop};
    bool growPending_{false};
};
