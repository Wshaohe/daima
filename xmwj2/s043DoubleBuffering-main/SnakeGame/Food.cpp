#include "Food.h"

#include <algorithm>

void Food::Spawn(int width, int height, const std::vector<Point>& snakeBody, std::mt19937& rng) {
    std::uniform_int_distribution<int> distX(0, width - 1);
    std::uniform_int_distribution<int> distY(0, height - 1);

    while (true) {
        Point candidate{distX(rng), distY(rng)};
        const auto it = std::find(snakeBody.begin(), snakeBody.end(), candidate);
        if (it == snakeBody.end()) {
            pos_ = candidate;
            return;
        }
    }
}

void Food::SetPosition(const Point& p) {
    pos_ = p;
}

const Point& Food::GetPosition() const {
    return pos_;
}
