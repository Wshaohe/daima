#pragma once

#include "Common.h"

#include <string>
#include <vector>

struct SaveData {
    std::vector<Point> snakeBody;
    Direction direction{Direction::Stop};
    Point food{};
    int score{0};
    GameState state{GameState::Running};
};

class SaveSystem {
public:
    bool Save(const std::string& filePath, const SaveData& data) const;
    bool Load(const std::string& filePath, SaveData& outData) const;
};
