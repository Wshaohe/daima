#pragma once

#include "Food.h"
#include "Input.h"
#include "Renderer.h"
#include "SaveSystem.h"
#include "Snake.h"

#include <random>
#include <string>

class Game {
public:
    Game();
    bool Initialize();
    void Run();

private:
    void Reset();
    void HandleInput();
    void Update();
    void Render();

    bool IsWallCollision(const Point& p) const;
    bool IsDirectionAction(InputAction action) const;
    Direction ToDirection(InputAction action) const;

    int width_{30};
    int height_{20};
    int score_{0};

    GameState state_{GameState::Start};
    Snake snake_;
    Food food_;
    Renderer renderer_;
    Input input_;
    SaveSystem saveSystem_;

    std::mt19937 rng_;
    std::string statusText_;
    std::string saveFilePath_{"snake_save.txt"};
};
