#include "Snake.h"

void Snake::Reset(int startX, int startY) {
    body_.clear();
    body_.push_back({startX, startY});
    body_.push_back({startX - 1, startY});
    body_.push_back({startX - 2, startY});
    dir_ = Direction::Right;
    growPending_ = false;
}

void Snake::SetDirection(Direction newDir) {
    if (newDir == Direction::Stop) {
        return;
    }
    if (IsOpposite(dir_, newDir)) {
        return;
    }
    dir_ = newDir;
}

void Snake::Move() {
    if (dir_ == Direction::Stop || body_.empty()) {
        return;
    }

    Point next = body_.front();
    switch (dir_) {
    case Direction::Left:
        --next.x;
        break;
    case Direction::Right:
        ++next.x;
        break;
    case Direction::Up:
        --next.y;
        break;
    case Direction::Down:
        ++next.y;
        break;
    case Direction::Stop:
        break;
    }

    body_.insert(body_.begin(), next);
    if (!growPending_) {
        body_.pop_back();
    } else {
        growPending_ = false;
    }
}

void Snake::Grow() {
    growPending_ = true;
}

bool Snake::Occupies(const Point& p, bool includeHead) const {
    const std::size_t start = includeHead ? 0 : 1;
    for (std::size_t i = start; i < body_.size(); ++i) {
        if (body_[i] == p) {
            return true;
        }
    }
    return false;
}

bool Snake::SelfCollision() const {
    if (body_.size() < 2) {
        return false;
    }
    const Point& head = body_.front();
    for (std::size_t i = 1; i < body_.size(); ++i) {
        if (body_[i] == head) {
            return true;
        }
    }
    return false;
}

const Point& Snake::GetHead() const {
    return body_.front();
}

const std::vector<Point>& Snake::GetBody() const {
    return body_;
}

Direction Snake::GetDirection() const {
    return dir_;
}

void Snake::Restore(const std::vector<Point>& body, Direction dir) {
    body_ = body;
    dir_ = dir;
    growPending_ = false;
}

bool Snake::IsOpposite(Direction a, Direction b) const {
    return (a == Direction::Left && b == Direction::Right) ||
           (a == Direction::Right && b == Direction::Left) ||
           (a == Direction::Up && b == Direction::Down) ||
           (a == Direction::Down && b == Direction::Up);
}
