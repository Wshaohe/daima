#include "Renderer.h"

#include <algorithm>

Renderer::Renderer(int boardWidth, int boardHeight)
    : boardWidth_(boardWidth),
      boardHeight_(boardHeight),
      renderWidth_(std::max(70, boardWidth + 4)),
      renderHeight_(boardHeight + 8),
      screen_(renderHeight_, std::string(renderWidth_, ' ')) {}

Renderer::~Renderer() {
    if (bufferA_ != INVALID_HANDLE_VALUE) {
        CloseHandle(bufferA_);
    }
    if (bufferB_ != INVALID_HANDLE_VALUE) {
        CloseHandle(bufferB_);
    }
}

bool Renderer::Initialize() {
    bufferA_ = CreateConsoleScreenBuffer(
        GENERIC_WRITE,
        FILE_SHARE_WRITE,
        nullptr,
        CONSOLE_TEXTMODE_BUFFER,
        nullptr);

    bufferB_ = CreateConsoleScreenBuffer(
        GENERIC_WRITE,
        FILE_SHARE_WRITE,
        nullptr,
        CONSOLE_TEXTMODE_BUFFER,
        nullptr);

    if (bufferA_ == INVALID_HANDLE_VALUE || bufferB_ == INVALID_HANDLE_VALUE) {
        return false;
    }

    HideCursor(bufferA_);
    HideCursor(bufferB_);
    SetConsoleActiveScreenBuffer(bufferA_);
    return true;
}

void Renderer::BeginFrame() {
    for (auto& line : screen_) {
        line.assign(renderWidth_, ' ');
    }
}

void Renderer::DrawBorder() {
    const int top = 0;
    const int bottom = boardHeight_ + 1;

    for (int x = 0; x < boardWidth_ + 2; ++x) {
        screen_[top][x] = '#';
        screen_[bottom][x] = '#';
    }

    for (int y = 1; y <= boardHeight_; ++y) {
        screen_[y][0] = '#';
        screen_[y][boardWidth_ + 1] = '#';
    }
}

void Renderer::DrawSnake(const std::vector<Point>& body) {
    if (body.empty()) {
        return;
    }

    const Point& head = body.front();
    if (head.y >= 0 && head.y < boardHeight_ && head.x >= 0 && head.x < boardWidth_) {
        screen_[head.y + 1][head.x + 1] = 'O';
    }

    for (std::size_t i = 1; i < body.size(); ++i) {
        const Point& p = body[i];
        if (p.y >= 0 && p.y < boardHeight_ && p.x >= 0 && p.x < boardWidth_) {
            screen_[p.y + 1][p.x + 1] = 'o';
        }
    }
}

void Renderer::DrawFood(const Point& food) {
    if (food.y >= 0 && food.y < boardHeight_ && food.x >= 0 && food.x < boardWidth_) {
        screen_[food.y + 1][food.x + 1] = 'F';
    }
}

void Renderer::DrawText(int row, const std::string& text) {
    if (row < 0 || row >= renderHeight_) {
        return;
    }
    const int count = std::min(static_cast<int>(text.size()), renderWidth_);
    for (int i = 0; i < count; ++i) {
        screen_[row][i] = text[i];
    }
}

void Renderer::Present() {
    HANDLE backBuffer = useBufferA_ ? bufferB_ : bufferA_;
    DWORD written = 0;

    for (int row = 0; row < renderHeight_; ++row) {
        COORD coord{0, static_cast<SHORT>(row)};
        WriteConsoleOutputCharacterA(
            backBuffer,
            screen_[row].c_str(),
            static_cast<DWORD>(screen_[row].size()),
            coord,
            &written);
    }

    SetConsoleActiveScreenBuffer(backBuffer);
    useBufferA_ = !useBufferA_;
}

void Renderer::HideCursor(HANDLE h) const {
    CONSOLE_CURSOR_INFO cci{};
    cci.bVisible = FALSE;
    cci.dwSize = 1;
    SetConsoleCursorInfo(h, &cci);
}
