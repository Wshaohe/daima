#include "Game.h"

#include <chrono>
#include <sstream>
#include <thread>
#include <windows.h>

Game::Game()
    : renderer_(width_, height_),
      rng_(static_cast<unsigned int>(std::chrono::steady_clock::now().time_since_epoch().count())) {}

bool Game::Initialize() {
    SetConsoleOutputCP(CP_UTF8);
    if (!renderer_.Initialize()) {
        return false;
    }
    Reset();
    state_ = GameState::Start;
    statusText_ = "按 Enter 开始，P 暂停，K 存档，L 读档，Q 退出";
    return true;
}

void Game::Run() {
    while (state_ != GameState::Exit) {
        HandleInput();
        if (state_ == GameState::Running) {
            Update();
        }
        Render();
        std::this_thread::sleep_for(std::chrono::milliseconds(110));
    }
}

void Game::Reset() {
    snake_.Reset(width_ / 2, height_ / 2);
    food_.Spawn(width_, height_, snake_.GetBody(), rng_);
    score_ = 0;
}

void Game::HandleInput() {
    const InputAction action = input_.PollAction();
    if (action == InputAction::None) {
        return;
    }

    if (action == InputAction::Quit) {
        state_ = GameState::Exit;
        return;
    }

    if (action == InputAction::Start) {
        if (state_ == GameState::Start || state_ == GameState::GameOver) {
            Reset();
            state_ = GameState::Running;
            statusText_ = "游戏进行中";
        }
        return;
    }

    if (action == InputAction::PauseToggle) {
        if (state_ == GameState::Running) {
            state_ = GameState::Paused;
            statusText_ = "已暂停，按 P 继续";
        } else if (state_ == GameState::Paused) {
            state_ = GameState::Running;
            statusText_ = "继续游戏";
        }
        return;
    }

    if (action == InputAction::Save) {
        SaveData data;
        data.snakeBody = snake_.GetBody();
        data.direction = snake_.GetDirection();
        data.food = food_.GetPosition();
        data.score = score_;
        data.state = state_;
        statusText_ = saveSystem_.Save(saveFilePath_, data) ? "存档成功: snake_save.txt" : "存档失败";
        return;
    }

    if (action == InputAction::Load) {
        SaveData data;
        if (saveSystem_.Load(saveFilePath_, data) && !data.snakeBody.empty()) {
            snake_.Restore(data.snakeBody, data.direction);
            food_.SetPosition(data.food);
            score_ = data.score;
            state_ = (data.state == GameState::Paused) ? GameState::Paused : GameState::Running;
            statusText_ = "读档成功";
        } else {
            statusText_ = "读档失败：未找到或格式错误";
        }
        return;
    }

    if (state_ == GameState::Running && IsDirectionAction(action)) {
        snake_.SetDirection(ToDirection(action));
    }
}

void Game::Update() {
    snake_.Move();

    if (IsWallCollision(snake_.GetHead())) {
        state_ = GameState::GameOver;
        statusText_ = "撞墙，游戏结束。按 Enter 重新开始";
        return;
    }

    if (snake_.SelfCollision()) {
        state_ = GameState::GameOver;
        statusText_ = "撞到自己，游戏结束。按 Enter 重新开始";
        return;
    }

    if (snake_.GetHead() == food_.GetPosition()) {
        score_ += 10;
        snake_.Grow();
        food_.Spawn(width_, height_, snake_.GetBody(), rng_);
    }
}

void Game::Render() {
    renderer_.BeginFrame();
    renderer_.DrawBorder();
    renderer_.DrawSnake(snake_.GetBody());
    renderer_.DrawFood(food_.GetPosition());

    std::ostringstream oss;
    oss << "分数: " << score_;
    renderer_.DrawText(height_ + 3, oss.str());
    renderer_.DrawText(height_ + 4, "操作: WASD/方向键移动, P暂停, K存档, L读档, Q退出");

    switch (state_) {
    case GameState::Start:
        renderer_.DrawText(height_ + 5, "状态: 开始界面 (按 Enter 开始)");
        break;
    case GameState::Running:
        renderer_.DrawText(height_ + 5, "状态: 运行中");
        break;
    case GameState::Paused:
        renderer_.DrawText(height_ + 5, "状态: 暂停");
        break;
    case GameState::GameOver:
        renderer_.DrawText(height_ + 5, "状态: 结束");
        break;
    case GameState::Exit:
        renderer_.DrawText(height_ + 5, "状态: 退出");
        break;
    }

    renderer_.DrawText(height_ + 6, statusText_);
    renderer_.Present();
}

bool Game::IsWallCollision(const Point& p) const {
    return p.x < 0 || p.x >= width_ || p.y < 0 || p.y >= height_;
}

bool Game::IsDirectionAction(InputAction action) const {
    return action == InputAction::MoveLeft || action == InputAction::MoveRight ||
           action == InputAction::MoveUp || action == InputAction::MoveDown;
}

Direction Game::ToDirection(InputAction action) const {
    switch (action) {
    case InputAction::MoveLeft:
        return Direction::Left;
    case InputAction::MoveRight:
        return Direction::Right;
    case InputAction::MoveUp:
        return Direction::Up;
    case InputAction::MoveDown:
        return Direction::Down;
    default:
        return Direction::Stop;
    }
}
