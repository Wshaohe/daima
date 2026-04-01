#include "SaveSystem.h"

#include <fstream>

bool SaveSystem::Save(const std::string& filePath, const SaveData& data) const {
    std::ofstream out(filePath, std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    out << "score " << data.score << '\n';
    out << "direction " << static_cast<int>(data.direction) << '\n';
    out << "state " << static_cast<int>(data.state) << '\n';
    out << "food " << data.food.x << ' ' << data.food.y << '\n';
    out << "length " << data.snakeBody.size() << '\n';

    for (const Point& p : data.snakeBody) {
        out << p.x << ' ' << p.y << '\n';
    }

    return true;
}

bool SaveSystem::Load(const std::string& filePath, SaveData& outData) const {
    std::ifstream in(filePath);
    if (!in.is_open()) {
        return false;
    }

    std::string tag;
    int directionInt = 0;
    int stateInt = 0;
    std::size_t length = 0;

    if (!(in >> tag >> outData.score) || tag != "score") {
        return false;
    }
    if (!(in >> tag >> directionInt) || tag != "direction") {
        return false;
    }
    if (!(in >> tag >> stateInt) || tag != "state") {
        return false;
    }
    if (!(in >> tag >> outData.food.x >> outData.food.y) || tag != "food") {
        return false;
    }
    if (!(in >> tag >> length) || tag != "length") {
        return false;
    }

    outData.snakeBody.clear();
    outData.snakeBody.reserve(length);

    for (std::size_t i = 0; i < length; ++i) {
        Point p{};
        if (!(in >> p.x >> p.y)) {
            return false;
        }
        outData.snakeBody.push_back(p);
    }

    outData.direction = static_cast<Direction>(directionInt);
    outData.state = static_cast<GameState>(stateInt);
    return true;
}
